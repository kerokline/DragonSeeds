/*
 * The state file (state_file.h).
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "overlay.h"
#include "platform.h"
#include "state_file.h"

#define RAM_ADDRESS 0x80000000u
#define RAM_SIZE 0x200000u
#define SCRATCHPAD_ADDRESS 0x1F800000u
#define SCRATCHPAD_SIZE 0x400u
#define PAGE_SIZE 0x1000u
#define PAGE_COUNT (RAM_SIZE / PAGE_SIZE + 1) /* the last one is the scratchpad */
#define LINK_BITS 0xFFFFFFu

/* The memory that the PS1 would have now, and the memory that the file has. */
static unsigned char sNow[PAGE_COUNT * PAGE_SIZE];
static unsigned char sInFile[PAGE_COUNT * PAGE_SIZE];

static FILE *sFile;
static const char *sPath;
static unsigned int sPass;
static PassRange sRange;

/* All objects of the game, in the order of their host addresses. */
static const DataObject **sObjects;
static size_t sObjectCount;

/* -------------------------------------------------------- from the host to the PS1 */

static int CompareObjects(const void *a, const void *b)
{
    size_t one = (size_t)(*(const DataObject *const *)a)->address;
    size_t other = (size_t)(*(const DataObject *const *)b)->address;

    return (one > other) - (one < other);
}

static size_t AddObjects(const DataTable *const *tables, size_t count, int fill, size_t at)
{
    size_t i, j;

    for (i = 0; i < count; i++) {
        for (j = 0; j < tables[i]->object_count; j++) {
            if (tables[i]->objects[j].fill == fill) {
                if (sObjects != NULL) {
                    sObjects[at] = &tables[i]->objects[j];
                }
                at++;
            }
        }
    }
    return at;
}

static size_t AddAll(void)
{
    return AddObjects(gGame->bss_tables, gGame->bss_table_count, 0, AddObjects(gGame->tables, gGame->table_count, 1, 0));
}

static void FindObjects(void)
{
    sObjectCount = AddAll();
    sObjects = malloc(sObjectCount * sizeof(*sObjects));
    if (sObjects == NULL) {
        Platform_Stop("There is not sufficient memory for the state file.");
    }
    AddAll();
    qsort(sObjects, sObjectCount, sizeof(*sObjects), CompareObjects);
}

/* The PS1 offset of the byte OFFSET of a host object. */
static size_t Ps1Offset(const DataType *type, size_t offset)
{
    size_t i, ps1 = 0;

    for (;;) {
        if ((type->kind == DATA_ARRAY || type->kind == DATA_TEXT) && offset < type->size) {
            ps1 += offset / type->elem->size * type->elem->ps1_size;
            offset %= type->elem->size;
            type = type->elem;
        } else if (type->kind == DATA_STRUCT && offset < type->size) {
            const DataField *field = NULL;

            for (i = 0; i < type->count; i++) {
                const DataField *other = &type->fields[i];

                if (other->get == NULL && offset >= other->offset && offset - other->offset < other->type->size) {
                    field = other;
                }
            }
            if (field == NULL) {
                return ps1 + offset; /* a bit field or a gap */
            }
            ps1 += field->ps1_offset;
            offset -= field->offset;
            type = field->type;
        } else {
            return ps1 + offset;
        }
    }
}

/* The PS1 address of a place in the host memory. */
static unsigned int AddressOf(const void *place)
{
    size_t low = 0, high = sObjectCount, at = (size_t)place;
    unsigned int address;

    if (place == NULL) {
        return 0;
    }
    address = Ps1_AddressOf(place);
    if (address != 0) {
        return address;
    }
    while (low < high) {
        size_t middle = (low + high) / 2;

        if ((size_t)sObjects[middle]->address <= at) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    if (low != 0) {
        const DataObject *object = sObjects[low - 1];
        size_t offset = at - (size_t)object->address;

        if (offset < object->type->size) {
            return object->ps1_address + (unsigned int)Ps1Offset(object->type, offset);
        }
        if (offset == object->type->size) {
            return object->ps1_address + (unsigned int)object->type->ps1_size; /* the end of an array */
        }
    }
    return STATE_NO_ADDRESS;
}

static unsigned int AddressOfFunction(void (*function)(void))
{
    size_t i, j;

    if (function == NULL) {
        return 0;
    }
    for (i = 0; i < gGame->function_table_count; i++) {
        for (j = 0; j < gGame->function_tables[i]->function_count; j++) {
            if (gGame->function_tables[i]->functions[j].address == function) {
                return gGame->function_tables[i]->functions[j].ps1_address;
            }
        }
    }
    return STATE_NO_ADDRESS;
}

static unsigned int Ps1Link(unsigned int link)
{
    return Ps1_IsLink(link) ? AddressOf(Ps1_LinkTarget(link)) & LINK_BITS : link;
}

/* ----------------------------------------------------------------- the objects */

static void PutNumber(unsigned char *to, unsigned long long number, size_t size)
{
    size_t i;

    for (i = 0; i < size; i++) {
        to[i] = (unsigned char)(number >> (8 * i));
    }
}

static unsigned int GetWord(const unsigned char *from)
{
    return from[0] | (unsigned int)from[1] << 8 | (unsigned int)from[2] << 16 | (unsigned int)from[3] << 24;
}

static void PutBits(unsigned char *to, const DataField *field, unsigned long long number)
{
    size_t i;

    for (i = 0; i < field->type->count; i++) {
        size_t bit = (size_t)field->ps1_bit + i;
        unsigned int mask = 1u << (bit % 8);

        to[bit / 8] = (unsigned char)((to[bit / 8] & ~mask) | ((number >> i & 1) != 0 ? mask : 0));
    }
}

static void PutValue(unsigned char *to, const DataType *type, const unsigned char *from)
{
    size_t i;

    switch (type->kind) {
    case DATA_PTR:
    case DATA_PS1_ADDR: {
        void *pointer;

        memcpy(&pointer, from, sizeof pointer);
        PutNumber(to, AddressOf(pointer), 4);
        return;
    }
    case DATA_FUNC: {
        void (*function)(void);

        memcpy(&function, from, sizeof function);
        PutNumber(to, AddressOfFunction(function), 4);
        return;
    }
    case DATA_ARRAY:
    case DATA_TEXT:
        if (type->elem->kind != DATA_ARRAY && type->elem->kind != DATA_STRUCT && type->size == type->ps1_size) {
            memcpy(to, from, type->size); /* numbers: a pointer has another size */
            return;
        }
        for (i = 0; i < type->count; i++) {
            PutValue(to + i * type->elem->ps1_size, type->elem, from + i * type->elem->size);
        }
        return;
    case DATA_STRUCT:
        for (i = 0; i < type->count; i++) {
            const DataField *field = &type->fields[i];
            unsigned char *part = to + field->ps1_offset;

            if (field->get != NULL) {
                long long number = field->get(from);

                PutBits(part, field, field->link ? Ps1Link((unsigned int)number) : (unsigned long long)number);
                continue;
            }
            PutValue(part, field->type, from + field->offset);
            if (field->link) {
                unsigned int word = GetWord(part);

                PutNumber(part, (word & ~LINK_BITS) | Ps1Link(word & LINK_BITS), 4);
            }
        }
        return;
    case DATA_INT:
    case DATA_UINT:
    case DATA_FLOAT:
    case DATA_OPAQUE:
        if (type->size == type->ps1_size) {
            memcpy(to, from, type->size);
            return;
        }
        break;
    case DATA_INT_BITS:
    case DATA_UINT_BITS:
        break;
    }
    Platform_Stop("The state file has no form for a type of %lu bytes.", (unsigned long)type->size);
}

static void PutImage(const char *image)
{
    size_t i;

    for (i = 0; i < sObjectCount; i++) {
        const DataObject *object = sObjects[i];

        if (strcmp(object->image, image) == 0) {
            PutValue(&sNow[object->ps1_address - RAM_ADDRESS], object->type, object->address);
        }
    }
}

static void PutFixed(unsigned int start, size_t size, unsigned char *to)
{
    size_t i;

    /* Ps1_FindAddress knows the RAM from its lowest fixed address. */
    for (i = 0; i < size; i += SCRATCHPAD_SIZE) {
        const void *from = Ps1_FindAddress(start + (unsigned int)i);

        if (from != NULL) {
            memcpy(to + i, from, SCRATCHPAD_SIZE);
        }
    }
}

/* -------------------------------------------------------------------- the file */

static void Write(const void *bytes, size_t size)
{
    if (fwrite(bytes, 1, size, sFile) != size) {
        Platform_Stop("The program cannot write the file %s.", sPath);
    }
}

static void WriteNumber(unsigned int number)
{
    unsigned char bytes[4];

    PutNumber(bytes, number, 4);
    Write(bytes, 4);
}

static void WritePages(void)
{
    unsigned int i, count = 0;

    for (i = 0; i < PAGE_COUNT; i++) {
        count += memcmp(&sNow[i * PAGE_SIZE], &sInFile[i * PAGE_SIZE], PAGE_SIZE) != 0;
    }
    WriteNumber(count);
    for (i = 0; i < PAGE_COUNT; i++) {
        if (memcmp(&sNow[i * PAGE_SIZE], &sInFile[i * PAGE_SIZE], PAGE_SIZE) != 0) {
            WriteNumber(i == PAGE_COUNT - 1 ? SCRATCHPAD_ADDRESS : RAM_ADDRESS + i * PAGE_SIZE);
            Write(&sNow[i * PAGE_SIZE], PAGE_SIZE);
        }
    }
    memcpy(sInFile, sNow, sizeof sInFile);
}

int State_ReadRange(const char *text, PassRange *range)
{
    char more;

    if (text == NULL) {
        text = "1-999999/50";
    }
    return text[strspn(text, "0123456789-/")] == '\0' &&
           sscanf(text, "%7u-%7u/%7u%c", &range->first, &range->last, &range->step, &more) == 3 &&
           range->first != 0 && range->last >= range->first && range->step != 0;
}

int State_IsInRange(const PassRange *range, unsigned int pass)
{
    return pass >= range->first && pass <= range->last && (pass - range->first) % range->step == 0;
}

int State_Open(const char *path, const char *passes)
{
    char disc[4] = { 0 };

    if (!State_ReadRange(passes, &sRange)) {
        return 0;
    }
    sPath = path;
    sFile = fopen(path, "wb");
    if (sFile == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    FindObjects();
    memcpy(disc, gGame->disc, 2);
    Write("DSSTATE1", 8);
    Write(disc, 4);
    Write("nat", 4);
    return 1;
}

void State_NextPass(void)
{
    const char *overlay = Overlay_Current();
    char name[4] = { 0 };

    sPass++;
    if (sFile == NULL || !State_IsInRange(&sRange, sPass)) {
        return;
    }
    PutFixed(RAM_ADDRESS, RAM_SIZE, sNow);
    PutFixed(SCRATCHPAD_ADDRESS, SCRATCHPAD_SIZE, &sNow[(PAGE_COUNT - 1) * PAGE_SIZE]);
    PutImage("exe");
    if (overlay != NULL) {
        PutImage(overlay);
        memcpy(name, overlay, 2);
    }
    Write("PASS", 4);
    WriteNumber(sPass);
    Write(name, 4);
    WritePages();
}

void State_Close(void)
{
    if (sFile == NULL) {
        return;
    }
    Write("ENDS", 4);
    if (fclose(sFile) != 0) {
        Platform_Stop("The program cannot write the file %s.", sPath);
    }
    sFile = NULL;
}

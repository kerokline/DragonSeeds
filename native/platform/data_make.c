/*
 * To make the data files from the disc of the player (data_make.h).
 *
 * The loader tables give the PS1 address and the PS1 layout of each object. So this file reads
 * the bytes of the disc, and it never uses the memory of the game. tools/native/gendata.py has
 * the same rules, and the comments here name its functions.
 */
#include "data_make.h"

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "disc_image.h"
#include "disc_version.h"
#include "overlay.h"
#include "platform.h"
#include "sha1.h"

/* Add 1 when the form of the files changes and no table does. */
#define MAKE_VERSION 1

/* The exe loads at 0x80010000, and its file has a header of 0x800 bytes before that. */
#define EXE_FILE_ADDRESS (0x80010000u - 0x800u)

#define PATH_ROOM 1024
#define REFERENCE_ROOM 512
#define NUMBERS_IN_LINE 16

typedef struct {
    const char *name;
    unsigned int address; /* of the first byte of the file */
    unsigned int size;
    unsigned char *bytes;
} Image;

/* One file that this program writes. */
typedef struct {
    FILE *file;
    const DataTable *table;
    const DataObject *object;
} Output;

static void *Memory(size_t size)
{
    void *memory = malloc(size != 0 ? size : 1);

    if (memory == NULL) {
        Platform_Stop("The computer has no more memory for the game data.");
    }
    return memory;
}

/* ------------------------------------------------------------ the images */

static void ReadImage(const char *name, Image *image)
{
    int is_exe = strcmp(name, "exe") == 0;
    unsigned int at;
    DiscFile file;
    char is[41];
    Sha1 sha;
    size_t i;

    if (!(is_exe ? Disc_FindFile(Version_Get()->boot_file, &file) : Overlay_FindFile(name, &file))) {
        Platform_Stop("The disc does not have the file of the image %s.", name);
    }
    image->name = name;
    image->address = is_exe ? EXE_FILE_ADDRESS : Version_Get()->overlay_address;
    image->size = file.size;
    image->bytes = Memory((size_t)file.size + DISC_SECTOR_SIZE);
    for (at = 0; at < file.size; at += DISC_SECTOR_SIZE) {
        Disc_ReadSector(file.sector + (int)(at / DISC_SECTOR_SIZE), image->bytes + at);
    }
    Sha1Start(&sha);
    Sha1Add(&sha, image->bytes, image->size);
    Sha1End(&sha, is);
    for (i = 0; i < gGame->table_count; i++) {
        if (strcmp(gGame->tables[i]->image, name) == 0 && strcmp(gGame->tables[i]->image_sha1, is) != 0) {
            Platform_Stop("The file %s of this disc is not the one that this program knows. Its SHA-1 is %s. "
                          "It must be %s.", file.name, is, gGame->tables[i]->image_sha1);
        }
    }
}

static const unsigned char *BytesOf(const Image *image, const DataObject *object)
{
    unsigned int at = object->ps1_address - image->address;

    if (object->ps1_address < image->address || at > image->size || object->type->ps1_size > image->size - at) {
        Platform_Stop("The object %s:%s is not in its image. This is an error of the build.", image->name,
                      object->name);
    }
    return image->bytes + at;
}

/* ---------------------------------------------------------- the references */

/* The size of the integer type with this id ("u8", "s16"), or 0. */
static size_t IntegerSize(const char *id)
{
    return id[0] != 'u' && id[0] != 's'  ? 0
           : strcmp(id + 1, "8") == 0  ? 1
           : strcmp(id + 1, "16") == 0 ? 2
           : strcmp(id + 1, "32") == 0 ? 4
                                       : 0;
}

/* Resolver.descend: write the path of the part at OFFSET that has the type TARGET. The result
   is 0 if there is no such part. PATH has a wrong text then. */
static int FindPart(const DataType *type, size_t offset, const char *target, char *path, size_t room)
{
    size_t i, target_size = IntegerSize(target);
    int length;

    *path = 0;
    if (offset == 0 && (strcmp(target, "void") == 0 || strcmp(target, type->id) == 0)) {
        return 1;
    }
    if ((type->kind == DATA_ARRAY || type->kind == DATA_TEXT) && type->elem->ps1_size != 0) {
        length = snprintf(path, room, "[%lu]", (unsigned long)(offset / type->elem->ps1_size));
        if ((size_t)length < room && FindPart(type->elem, offset % type->elem->ps1_size, target, path + length,
                                              room - (size_t)length)) {
            return 1;
        }
    } else if (type->kind == DATA_STRUCT) {
        for (i = 0; i < type->count; i++) {
            const DataField *field = &type->fields[i];

            if (field->set != NULL || offset < field->ps1_offset
                || offset - field->ps1_offset >= field->type->ps1_size) {
                continue;
            }
            length = snprintf(path, room, ".%s", field->name);
            if ((size_t)length < room && FindPart(field->type, offset - field->ps1_offset, target, path + length,
                                                  room - (size_t)length)) {
                return 1;
            }
        }
    }
    *path = 0;
    return offset == 0 && target_size != 0
           && (target_size == 1 || ((type->kind == DATA_INT || type->kind == DATA_UINT) && type->ps1_size == target_size));
}

/* Resolver.find: the objects of the C file come first, and then those that it declares. */
static void WriteReference(const Output *out, unsigned int address, const char *target)
{
    const DataTable *table = out->table;
    const DataObject *found = NULL;
    char path[REFERENCE_ROOM], first[REFERENCE_ROOM];
    size_t i;
    int fill;

    for (fill = 1; fill >= 0; fill--) {
        for (i = 0; i < table->object_count; i++) {
            const DataObject *object = &table->objects[i];
            size_t size = object->type->ps1_size != 0 ? object->type->ps1_size : 1;

            if (object->fill != fill || address < object->ps1_address || address - object->ps1_address >= size
                || !FindPart(object->type, address - object->ps1_address, target, path, sizeof path)) {
                continue;
            }
            if (found == NULL) {
                found = object;
                memcpy(first, path, sizeof first);
            } else if (strcmp(found->image, object->image) != 0) {
                Platform_Stop("The object %s points to 0x%08X, and two images have an object there. "
                              "This is an error of the build.", out->object->name, address);
            }
        }
    }
    if (found == NULL) {
        Platform_Stop("The object %s points to 0x%08X, and no object is there. This is an error of the build.",
                      out->object->name, address);
    }
    fprintf(out->file, "\"%s%s%s%s\"", strcmp(found->image, table->image) != 0 ? found->image : "",
            strcmp(found->image, table->image) != 0 ? ":" : "", found->name, first);
}

static void WriteFunction(const Output *out, unsigned int address)
{
    size_t i;

    for (i = 0; i < out->table->function_count; i++) {
        const DataFunction *function = &out->table->functions[i];

        if (function->ps1_address == address) {
            int own = strcmp(function->image, out->table->image) == 0;

            fprintf(out->file, "\"%s%s%s\"", own ? "" : function->image, own ? "" : ":", function->name);
            return;
        }
    }
    Platform_Stop("The object %s points to 0x%08X, and no function is there. This is an error of the build.",
                  out->object->name, address);
}

/* -------------------------------------------------------------- the values */

static unsigned int Get32(const unsigned char *from)
{
    return from[0] | (unsigned int)from[1] << 8 | (unsigned int)from[2] << 16 | (unsigned int)from[3] << 24;
}

/* COUNT bits of a number, with a sign if IS_SIGNED is 1. */
static void WriteInteger(FILE *file, unsigned long long bits, size_t count, int is_signed)
{
    long long number = (long long)bits;

    if (is_signed && bits >> (count - 1) & 1) {
        number -= 1LL << count;
    }
    fprintf(file, "%lld", number);
}

/* short_float: the fewest digits that give the same float again. */
static void WriteFloat(const Output *out, const unsigned char *at)
{
    float number;
    char text[64];
    int digits;

    memcpy(&number, at, sizeof number);
    if (!isfinite(number)) {
        Platform_Stop("The object %s has a float that is not a number.", out->object->name);
    }
    for (digits = 1; digits <= 9; digits++) {
        float again;

        snprintf(text, sizeof text, "%.*g", digits, (double)number);
        again = (float)strtod(text, NULL);
        if (memcmp(&again, &number, sizeof again) == 0) {
            break;
        }
    }
    fprintf(out->file, "%s%s", text, strpbrk(text, ".e") != NULL ? "" : ".0");
}

static void WriteString(FILE *file, const char *text)
{
    fputc('"', file);
    for (; *text != 0; text++) {
        if (*text == '"' || *text == '\\') {
            fputc('\\', file);
        }
        fputc(*text, file);
    }
    fputc('"', file);
}

static void WriteText(const Output *out, const DataType *type, const unsigned char *at)
{
    unsigned short *codes = Memory(type->count * 2 * sizeof *codes), *again = codes + type->count;
    char *text = Memory(type->count * TEXT_MOST_BYTES + 1);
    size_t i, length, byte;

    if (type->elem->ps1_size != sizeof *codes) {
        Platform_Stop("The text %s does not have codes of 2 bytes. This is an error of the build.", out->object->name);
    }
    for (i = 0; i < type->count; i++) {
        codes[i] = (unsigned short)(at[i * 2] | at[i * 2 + 1] << 8);
    }
    length = Text_FromCodes(codes, type->count, text);
    if (Text_ToCodes(text, length, again, type->count, &byte) != NULL
        || memcmp(codes, again, type->count * sizeof *codes) != 0) {
        Platform_Stop("The text %s does not give its codes again. This is an error of the program.", out->object->name);
    }
    WriteString(out->file, text);
    free(text);
    free(codes);
}

/* decode, json_value and json_text. TOP is 1 for the value of the object: it can have many lines. */
static void WriteValue(const Output *out, const DataType *type, const unsigned char *at, int top)
{
    size_t i, k;

    switch (type->kind) {
    case DATA_INT:
    case DATA_UINT: {
        unsigned long long bits = 0;

        for (i = 0; i < type->ps1_size; i++) {
            bits |= (unsigned long long)at[i] << i * 8;
        }
        WriteInteger(out->file, bits, type->ps1_size * 8, type->kind == DATA_INT);
        return;
    }
    case DATA_FLOAT:
        WriteFloat(out, at);
        return;
    case DATA_PTR:
    case DATA_FUNC:
    case DATA_PS1_ADDR: {
        unsigned int address = Get32(at);

        if (address == 0) {
            fputs("null", out->file);
        } else if (type->kind == DATA_PTR) {
            WriteReference(out, address, type->target);
        } else if (type->kind == DATA_FUNC) {
            WriteFunction(out, address);
        } else {
            fprintf(out->file, "\"PS1_ADDR(0x%08X)\"", address);
        }
        return;
    }
    case DATA_TEXT:
        WriteText(out, type, at);
        return;
    case DATA_ARRAY: {
        enum DataKind elem = type->elem->kind;
        size_t step = elem == DATA_INT || elem == DATA_UINT || elem == DATA_FLOAT ? NUMBERS_IN_LINE : 1;
        int lines = top && type->count > step;

        fputs(lines ? "[\n      " : "[", out->file);
        for (i = 0; i < type->count; i++) {
            fputs(i == 0 ? "" : lines && i % step == 0 ? ",\n      " : ", ", out->file);
            WriteValue(out, type->elem, at + i * type->elem->ps1_size, 0);
        }
        fputs(lines ? "\n    ]" : "]", out->file);
        return;
    }
    case DATA_STRUCT:
        fputc('{', out->file);
        for (i = 0; i < type->count; i++) {
            const DataField *field = &type->fields[i];

            fprintf(out->file, "%s\"%s\": ", i == 0 ? "" : ", ", field->name);
            if (field->set != NULL) {
                unsigned long long bits = 0;
                size_t width = field->type->count, first = (size_t)field->ps1_bit;

                for (k = 0; k * 8 < first + width; k++) {
                    bits |= (unsigned long long)at[field->ps1_offset + k] << k * 8;
                }
                WriteInteger(out->file, bits >> first & ((1ULL << width) - 1), width,
                             field->type->kind == DATA_INT_BITS);
            } else {
                WriteValue(out, field->type, at + field->ps1_offset, 0);
            }
        }
        fputc('}', out->file);
        return;
    case DATA_INT_BITS:
    case DATA_UINT_BITS:
    case DATA_OPAQUE:
        break;
    }
    Platform_Stop("The object %s has a type that the program cannot write. This is an error of the build.",
                  out->object->name);
}

/* --------------------------------------------------------------- the files */

static int ByAddress(const void *a, const void *b)
{
    unsigned int one = (*(const DataObject *const *)a)->ps1_address, other = (*(const DataObject *const *)b)->ps1_address;

    return (one > other) - (one < other);
}

/* Write the objects of one image and one group, in the order of nativedata.py: the C files in
   the order of the tables, and the objects of a file by address. The result is 0 if there are none. */
static int WriteObjects(FILE *file, const Image *image, const char *group, int first_image)
{
    size_t i, j, count, all = 0;

    for (i = 0; i < gGame->table_count; i++) {
        const DataTable *table = gGame->tables[i];
        const DataObject **objects;

        if (strcmp(table->image, image->name) != 0) {
            continue;
        }
        objects = Memory(table->object_count * sizeof *objects);
        for (j = count = 0; j < table->object_count; j++) {
            if (table->objects[j].fill && strcmp(table->objects[j].tag, group) == 0) {
                objects[count++] = &table->objects[j];
            }
        }
        qsort(objects, count, sizeof *objects, ByAddress);
        for (j = 0; j < count; j++) {
            const Output out = { file, table, objects[j] };

            if (all++ == 0) {
                fprintf(file, "%s    \"%s\": {\n    \"image_sha1\": \"%s\",\n    \"objects\": {\n", first_image ? "" : ",\n",
                        image->name, table->image_sha1);
            } else {
                fputs(",\n", file);
            }
            fprintf(file, "      \"%s\": {\n      \"type\": ", objects[j]->name);
            WriteString(file, objects[j]->label);
            fprintf(file, ", \"layout\": \"%s\",\n      \"value\": ", objects[j]->layout);
            WriteValue(&out, objects[j]->type, BytesOf(image, objects[j]), 1);
            fputs("\n      }", file);
        }
        free(objects);
    }
    if (all != 0) {
        fputs("\n    }\n    }", file);
    }
    return all != 0;
}

static void WriteGroup(const char *group, const Image *images, const char *folder)
{
    char path[PATH_ROOM], name[32];
    int first = 1;
    size_t i;
    FILE *file;

    Data_GroupFile(group, name, sizeof name);
    if ((size_t)snprintf(path, sizeof path, "%s/%s", folder, name) >= sizeof path) {
        Platform_Stop("The name of the data folder is too long.");
    }
    file = fopen(path, "wb");
    if (file == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    fprintf(file, "{\n  \"format\": \"dragon-seeds-data\",\n  \"format_version\": %d,\n  \"disc\": \"%s\",\n"
            "  \"group\": \"%s\",\n  \"text\": \"decoded\",\n  \"images\": {\n", DATA_FORMAT_VERSION, gGame->disc, group);
    for (i = 0; i < gGame->image_count; i++) {
        if (WriteObjects(file, &images[i], group, first)) {
            first = 0;
        }
    }
    fputs("\n  }\n}\n", file);
    if (ferror(file) | fclose(file)) {
        Platform_Stop("The program cannot write the file %s. Look at the free space of the drive.", path);
    }
}

void Data_Make(const char *folder, MakeProgress progress)
{
    Image *images = Memory(gGame->image_count * sizeof *images);
    size_t i;

    for (i = 0; i < gGame->image_count; i++) {
        ReadImage(gGame->images[i], &images[i]);
    }
    for (i = 0; i < gGame->group_count; i++) {
        progress((int)i, (int)gGame->group_count);
        WriteGroup(gGame->groups[i], images, folder);
    }
    for (i = 0; i < gGame->image_count; i++) {
        free(images[i].bytes);
    }
    free(images);
}

/* -------------------------------------------------------- the build number */

/* The 0 at the end goes in too, so "ab" and "c" differ from "a" and "bc". */
static void AddText(Sha1 *sha, const char *text)
{
    Sha1Add(sha, (const unsigned char *)text, (unsigned int)strlen(text) + 1);
}

static void AddNumber(Sha1 *sha, unsigned int number)
{
    char text[16];

    snprintf(text, sizeof text, "%u", number);
    AddText(sha, text);
}

static void AddNames(Sha1 *sha, const TextNameRow *rows, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        AddText(sha, rows[i].name);
        AddNumber(sha, rows[i].code);
    }
}

void Data_BuildNumber(char *text)
{
    const TextMap *map = gGame->text;
    size_t i, j;
    Sha1 sha;

    Sha1Start(&sha);
    AddNumber(&sha, MAKE_VERSION);
    AddNumber(&sha, DATA_FORMAT_VERSION);
    AddText(&sha, gGame->disc);
    for (i = 0; i < gGame->table_count; i++) {
        const DataTable *table = gGame->tables[i];

        AddText(&sha, table->image);
        AddText(&sha, table->image_sha1);
        for (j = 0; j < table->object_count; j++) {
            const DataObject *object = &table->objects[j];

            AddText(&sha, object->image);
            AddText(&sha, object->name);
            AddText(&sha, object->fill ? object->tag : "");
            AddText(&sha, object->layout);
            AddText(&sha, object->label);
            AddNumber(&sha, object->ps1_address);
        }
        for (j = 0; j < table->function_count; j++) {
            AddText(&sha, table->functions[j].image);
            AddText(&sha, table->functions[j].name);
            AddNumber(&sha, table->functions[j].ps1_address);
        }
    }
    for (i = 0; i < map->map_count; i++) {
        AddNumber(&sha, map->map[i].character);
        AddNumber(&sha, map->map[i].code);
    }
    AddNames(&sha, map->names, map->name_count);
    AddNames(&sha, map->pauses, map->pause_count);
    Sha1End(&sha, text);
}

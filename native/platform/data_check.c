/*
 * The check of the loader (data_load.h, Data_Check).
 *
 * It writes each object from the memory of the program, through the tables, and
 * not from the data file. So a wrong value, a wrong place and a wrong reference
 * are all differences. The output is a data file with "text": "raw": the glyph
 * codes are numbers. So `gendata.py check --text raw` reads it too.
 */
#include "data_load.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"

/* An object has this byte in all places before a fill. A part that the loader
   does not write keeps it, and then the compare shows a difference. */
#define NOT_WRITTEN 0xA5

static int ImageHas(const DataTable *table, const char *image)
{
    return strcmp(table->image, image) == 0;
}

static void ClearImage(const char *image)
{
    size_t i, j;

    for (i = 0; i < gGame->table_count; i++) {
        for (j = 0; ImageHas(gGame->tables[i], image) && j < gGame->tables[i]->object_count; j++) {
            const DataObject *object = &gGame->tables[i]->objects[j];

            if (object->fill) {
                memset(object->address, NOT_WRITTEN, object->type->size);
            }
        }
    }
}

/* If the loader stopped, tell how many objects of the image have a change. */
static void ReportStop(void)
{
    size_t i, j, k, all = 0, changed = 0;

    if (gDataFilling == NULL) {
        return;
    }
    for (i = 0; i < gGame->table_count; i++) {
        for (j = 0; ImageHas(gGame->tables[i], gDataFilling) && j < gGame->tables[i]->object_count; j++) {
            const DataObject *object = &gGame->tables[i]->objects[j];
            const unsigned char *bytes = object->address;

            if (!object->fill) {
                continue;
            }
            for (k = 0; k < object->type->size && bytes[k] == NOT_WRITTEN; k++) {
            }
            all++;
            changed += k < object->type->size;
        }
    }
    fprintf(stderr, "The loader stopped in the image %s. It wrote to %lu of %lu objects.\n", gDataFilling,
            (unsigned long)changed, (unsigned long)all);
}

/* ------------------------------------------------------------ to write back */

/* Write the name of the place AT, and go down to the smallest part that starts there. */
static int WriteReference(FILE *out, const DataTable *table, const void *at)
{
    size_t i, offset = 0;
    const DataObject *object = NULL;
    const DataType *type;

    for (i = 0; i < table->object_count && object == NULL; i++) {
        const DataObject *other = Data_FullObject(&table->objects[i]);

        offset = (size_t)at - (size_t)other->address;
        if (offset < other->type->size) {
            object = other;
        }
    }
    if (object == NULL) {
        return 0;
    }
    fputc('"', out);
    if (strcmp(object->image, table->image) != 0) {
        fprintf(out, "%s:", object->image);
    }
    fputs(object->name, out);
    for (type = object->type;;) {
        if (type->kind == DATA_ARRAY || type->kind == DATA_TEXT) {
            type = type->elem;
            fprintf(out, "[%lu]", (unsigned long)(offset / type->size));
            offset %= type->size;
        } else if (type->kind == DATA_STRUCT) {
            const DataField *field = NULL;

            for (i = 0; i < type->count && field == NULL; i++) {
                const DataField *other = &type->fields[i];

                if (other->get == NULL && offset >= other->offset && offset - other->offset < other->type->size) {
                    field = other;
                }
            }
            if (field == NULL) {
                break; /* a bit field or a gap: only the start of the structure has a name */
            }
            fprintf(out, ".%s", field->name);
            offset -= field->offset;
            type = field->type;
        } else {
            break;
        }
    }
    fputc('"', out);
    return offset == 0;
}

static int WriteFunction(FILE *out, const DataTable *table, void (*function)(void))
{
    size_t i;

    for (i = 0; i < table->function_count; i++) {
        const DataFunction *other = &table->functions[i];

        if (other->address == function) {
            int own = strcmp(other->image, table->image) == 0;

            fprintf(out, "\"%s%s%s\"", own ? "" : other->image, own ? "" : ":", other->name);
            return 1;
        }
    }
    return 0;
}

static void WriteValue(FILE *out, const DataTable *table, const DataObject *object, const DataType *type,
                       const char *at)
{
    size_t i;

    switch (type->kind) {
    case DATA_INT:
    case DATA_UINT: {
        long long number = 0;

        memcpy(&number, at, type->size);
        if (type->kind == DATA_INT && type->size < sizeof number) {
            long long sign = 1LL << (type->size * 8 - 1);

            number = (number ^ sign) - sign;
        }
        fprintf(out, "%lld", number);
        return;
    }
    case DATA_FLOAT: {
        char text[64];
        float number;

        memcpy(&number, at, sizeof number);
        snprintf(text, sizeof text, "%.9g", (double)number); /* 9 digits give each float again */
        fprintf(out, "%s%s", text, strpbrk(text, ".en") != NULL ? "" : ".0");
        return;
    }
    case DATA_PTR:
    case DATA_FUNC:
    case DATA_PS1_ADDR: {
        void *pointer;
        int found = 1;

        memcpy(&pointer, at, sizeof pointer);
        if (pointer == NULL) {
            fputs("null", out);
        } else if (type->kind == DATA_PTR) {
            found = WriteReference(out, table, pointer);
        } else if (type->kind == DATA_FUNC) {
            void (*function)(void);

            memcpy(&function, at, sizeof function);
            found = WriteFunction(out, table, function);
        } else {
            unsigned int address = Ps1_AddressOf(pointer);

            found = address != 0;
            fprintf(out, "\"PS1_ADDR(0x%08X)\"", address);
        }
        if (!found) {
            Platform_Stop("A pointer in the object %s goes to a place with no name.", object->name);
        }
        return;
    }
    case DATA_ARRAY:
    case DATA_TEXT:
        fputc('[', out);
        for (i = 0; i < type->count; i++) {
            fputs(i == 0 ? "" : i % 16 == 0 ? ",\n" : ", ", out);
            WriteValue(out, table, object, type->elem, at + i * type->elem->size);
        }
        fputc(']', out);
        return;
    case DATA_STRUCT:
        fputc('{', out);
        for (i = 0; i < type->count; i++) {
            const DataField *field = &type->fields[i];

            fprintf(out, "%s\"%s\": ", i == 0 ? "" : ", ", field->name);
            if (field->get != NULL) {
                fprintf(out, "%lld", field->get(at));
            } else {
                WriteValue(out, table, object, field->type, at + field->offset);
            }
        }
        fputc('}', out);
        return;
    case DATA_INT_BITS:
    case DATA_UINT_BITS:
    case DATA_OPAQUE:
        break;
    }
    Platform_Stop("The object %s has a type that the program cannot write.", object->name);
}

static void WriteTable(const DataTable *table, const char *folder)
{
    char path[1024], stem[128];
    size_t i;
    int first = 1;
    FILE *out;

    Data_FileStem(table, stem, sizeof stem);
    if ((size_t)snprintf(path, sizeof path, "%s/%s.json", folder, stem) >= sizeof path) {
        Platform_Stop("The name of the output folder is too long.");
    }
    out = fopen(path, "wb");
    if (out == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    fprintf(out, "{\n\"format\": \"dragon-seeds-data\", \"format_version\": %d, \"disc\": \"%s\",\n"
            "\"image\": \"%s\", \"image_sha1\": \"%s\",\n\"source\": \"%s\", \"text\": \"raw\",\n\"objects\": {\n",
            table->format_version, table->disc, table->image, table->image_sha1, table->source);
    for (i = 0; i < table->object_count; i++) {
        const DataObject *object = &table->objects[i];

        if (object->fill) {
            fprintf(out, "%s\"%s\": {\"layout\": \"%s\", \"tag\": \"%s\", \"value\": ", first ? "" : ",\n",
                    object->name, object->layout, object->tag);
            WriteValue(out, table, object, object->type, object->address);
            fputc('}', out);
            first = 0;
        }
    }
    fputs("\n}\n}\n", out);
    if (ferror(out) | fclose(out)) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
}

void Data_Check(const char *folder, const char *out)
{
    size_t i, pass;

    if (atexit(ReportStop) != 0) {
        Platform_Stop("The program cannot start the check.");
    }
    Data_SetFolder(folder);
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < gGame->image_count; i++) {
            ClearImage(gGame->images[i]);
            Data_FillImage(gGame->images[i]);
        }
    }
    /* All fills are complete now, so a fill that writes to another image shows too. */
    for (i = 0; i < gGame->table_count; i++) {
        WriteTable(gGame->tables[i], out);
    }
    printf("The program filled %lu images two times and wrote %lu files.\n", (unsigned long)gGame->image_count,
           (unsigned long)gGame->table_count);
}

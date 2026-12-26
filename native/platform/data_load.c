/* The loader of the game data (data_load.h). */
#include "data_load.h"

#include <dirent.h>
#include <errno.h>
#include <float.h>
#include <json-c/json.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "text_codes.h"
#include "wdc_names.h"

#if !defined(__BYTE_ORDER__) || __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error "The loader writes numbers for a little-endian machine only."
#endif

typedef struct json_object Json;

/* The file of one group in memory: all objects with one tag, of all images. */
typedef struct {
    const char *group;
    char name[32];
    Json *root, *images;
} File;

/* A place in a data file, for a message. Each part knows the part around it. */
typedef struct Place {
    const struct Place *around; /* null: this is the object */
    const char *name;           /* the object or the member. Null: an element */
    size_t index;
    const File *file;  /* only for the object */
    const char *image; /* the same */
} Place;

const GameSet *gGame;
const char *gDataFilling;
static const char *sFolder;
/* One file for each group of the game, in the order of gGame->groups. */
static File *sFiles;

/* ------------------------------------------------------------- messages */

static size_t PlaceText(const Place *place, char *text, size_t size, const File **file)
{
    size_t used = 0;
    int length;

    if (place->around == NULL) {
        *file = place->file;
        length = snprintf(text, size, "%s:%s", place->image, place->name);
    } else {
        used = PlaceText(place->around, text, size, file);
        length = place->name != NULL ? snprintf(text + used, size - used, ".%s", place->name)
                                     : snprintf(text + used, size - used, "[%lu]", (unsigned long)place->index);
    }
    used += length > 0 ? (size_t)length : 0;
    return used < size ? used : size - 1;
}

static void Bad(const Place *place, const char *format, ...) PLATFORM_FORMAT(2, 3) PLATFORM_NORETURN;
static void Bad(const Place *place, const char *format, ...)
{
    char where[256], what[512];
    const File *file = NULL;
    va_list args;

    PlaceText(place, where, sizeof where, &file);
    va_start(args, format);
    vsnprintf(what, sizeof what, format, args);
    va_end(args);
    Platform_Stop("The data file %s is not correct at %s. %s", file->name, where, what);
}

static void BadFile(const char *name, const char *what) PLATFORM_NORETURN;
static void BadFile(const char *name, const char *what)
{
    Platform_Stop("The data file %s is not correct. %s", name, what);
}

static void *Memory(size_t size)
{
    void *memory = malloc(size != 0 ? size : 1);

    if (memory == NULL) {
        Platform_Stop("The computer has no more memory for the game data.");
    }
    return memory;
}

/* --------------------------------------------------- the tables and names */

void Data_GroupFile(const char *group, char *name, size_t size)
{
    size_t i, length = strlen(group);

    if (length + sizeof ".json" > size) {
        Platform_Stop("The group %s has a name that is too long. This is an error of the build.", group);
    }
    for (i = 0; i < length; i++) {
        name[i] = group[i] >= 'A' && group[i] <= 'Z' ? (char)(group[i] - 'A' + 'a') : group[i];
    }
    memcpy(name + length, ".json", sizeof ".json");
}

const DataObject *Data_FullObject(const DataObject *object)
{
    size_t i, j;

    if (object->fill) {
        return object;
    }
    for (i = 0; i < gGame->table_count; i++) {
        const DataTable *table = gGame->tables[i];

        if (strcmp(table->image, object->image) != 0) {
            continue;
        }
        for (j = 0; j < table->object_count; j++) {
            const DataObject *other = &table->objects[j];

            if (other->fill && strcmp(other->name, object->name) == 0) {
                if (other->address != object->address) {
                    Platform_Stop("Two tables have different objects for %s:%s. This is an error of the build.",
                                  object->image, object->name);
                }
                return other;
            }
        }
    }
    return object;
}

/* The object with a value from the disc that has this name, or null. */
static const DataObject *FindFilled(const char *image, const char *name)
{
    size_t i, j;

    for (i = 0; i < gGame->table_count; i++) {
        const DataTable *table = gGame->tables[i];

        for (j = 0; strcmp(table->image, image) == 0 && j < table->object_count; j++) {
            if (table->objects[j].fill && strcmp(table->objects[j].name, name) == 0) {
                return &table->objects[j];
            }
        }
    }
    return NULL;
}

/* ------------------------------------------------------ to read the files */

static char *ReadText(const char *name, size_t *size)
{
    size_t length = strlen(sFolder) + strlen(name) + 2, used = 0, space = 1 << 16;
    char *path = Memory(length), *text = Memory(space);
    FILE *file;

    snprintf(path, length, "%s/%s", sFolder, name);
    file = fopen(path, "rb");
    if (file == NULL) {
        Platform_Stop("The program cannot open the data file %s: %s.", path, strerror(errno));
    }
    for (;;) {
        size_t got = fread(text + used, 1, space - used - 1, file);

        used += got;
        if (got == 0) {
            break;
        }
        if (space - used == 1) {
            char *more = realloc(text, space *= 2);

            if (more == NULL) {
                Platform_Stop("The computer has no more memory for the game data.");
            }
            text = more;
        }
    }
    if (ferror(file)) {
        Platform_Stop("The program cannot read the data file %s: %s.", path, strerror(errno));
    }
    fclose(file);
    free(path);
    text[used] = 0;
    *size = used;
    return text;
}

/* The number of members in the text, and in the tree. json-c keeps the last of
   two members with one name, and it gives no message. Then the text has more. */
static size_t MembersOfText(const char *text, size_t size)
{
    size_t i, count = 0;
    int string = 0;

    for (i = 0; i < size; i++) {
        if (string && text[i] == '\\') {
            i++;
        } else if (text[i] == '"') {
            string = !string;
        } else if (!string && text[i] == ':') {
            count++;
        }
    }
    return count;
}

static size_t MembersOfTree(Json *tree)
{
    size_t i, count = 0;

    if (json_object_is_type(tree, json_type_object)) {
        json_object_object_foreach(tree, name, value) {
            (void)name;
            count += 1 + MembersOfTree(value);
        }
    } else if (json_object_is_type(tree, json_type_array)) {
        for (i = 0; i < json_object_array_length(tree); i++) {
            count += MembersOfTree(json_object_array_get_idx(tree, i));
        }
    }
    return count;
}

static Json *Parse(const char *name)
{
    struct json_tokener *tokener = json_tokener_new();
    enum json_tokener_error error;
    size_t size;
    char *text = ReadText(name, &size);
    Json *tree;

    if (tokener == NULL) {
        Platform_Stop("The computer has no more memory for the game data.");
    }
    if (size >= INT_MAX) {
        BadFile(name, "It is too large.");
    }
    json_tokener_set_flags(tokener, JSON_TOKENER_STRICT | JSON_TOKENER_VALIDATE_UTF8);
    /* The length includes the 0 at the end, so json-c knows that the text is complete. */
    tree = json_tokener_parse_ex(tokener, text, (int)size + 1);
    error = json_tokener_get_error(tokener);
    if (tree == NULL || error != json_tokener_success) {
        Platform_Stop("The data file %s is not correct JSON at byte %lu: %s.", name,
                      (unsigned long)json_tokener_get_parse_end(tokener),
                      error == json_tokener_success ? "no value" : json_tokener_error_desc(error));
    }
    if (json_tokener_get_parse_end(tokener) < size) {
        BadFile(name, "It has more text after the end of the data.");
    }
    if (MembersOfText(text, size) != MembersOfTree(tree)) {
        BadFile(name, "One object of the file has a name two times.");
    }
    json_tokener_free(tokener);
    free(text);
    return tree;
}

/* A member that is text with no 0 in it, or null. */
static const char *TextMember(Json *tree, const char *name)
{
    Json *value;
    const char *text;

    if (!json_object_is_type(tree, json_type_object) || !json_object_object_get_ex(tree, name, &value)
        || !json_object_is_type(value, json_type_string)) {
        return NULL;
    }
    text = json_object_get_string(value);
    return strlen(text) == (size_t)json_object_get_string_len(value) ? text : NULL;
}

static void CheckHead(const File *file)
{
    const struct {
        const char *name, *want;
    } head[] = {
        { "format", "dragon-seeds-data" }, { "disc", gGame->disc }, { "group", file->group }, { "text", "decoded" },
    };
    Json *version;
    size_t i;

    if (!json_object_is_type(file->root, json_type_object)) {
        BadFile(file->name, "It does not have the members of a data file.");
    }
    if (!json_object_object_get_ex(file->root, "format_version", &version)
        || !json_object_is_type(version, json_type_int) || json_object_get_int64(version) != DATA_FORMAT_VERSION) {
        Platform_Stop("The data file %s does not have the format version %d of this program. Make the data files again.",
                      file->name, DATA_FORMAT_VERSION);
    }
    for (i = 0; i < sizeof head / sizeof head[0]; i++) {
        const char *found = TextMember(file->root, head[i].name);

        if (found == NULL || strcmp(found, head[i].want) != 0) {
            Platform_Stop("The data file %s is not for this program. Its \"%s\" is %s, and the program needs %s.",
                          file->name, head[i].name, found != NULL ? found : "not there", head[i].want);
        }
    }
}

/* Each image of a file must be the image of the program. Each object must be one that the
   program fills from this file. */
static void CheckNames(const File *file)
{
    json_object_object_foreach(file->images, image, part) {
        const char *sha1 = TextMember(part, "image_sha1");
        Json *objects;
        size_t i;

        for (i = 0; i < gGame->table_count && strcmp(gGame->tables[i]->image, image) != 0; i++) {
        }
        if (i == gGame->table_count) {
            Platform_Stop("The data file %s has the image %s, and this program does not have it.", file->name, image);
        }
        if (sha1 == NULL || strcmp(sha1, gGame->tables[i]->image_sha1) != 0) {
            Platform_Stop("The data file %s is not for this program. The \"image_sha1\" of its image %s is %s, and the "
                          "program needs %s.", file->name, image, sha1 != NULL ? sha1 : "not there",
                          gGame->tables[i]->image_sha1);
        }
        if (!json_object_object_get_ex(part, "objects", &objects) || !json_object_is_type(objects, json_type_object)) {
            Platform_Stop("The data file %s is not correct. Its image %s has no objects.", file->name, image);
        }
        json_object_object_foreach(objects, name, unused) {
            const DataObject *object = FindFilled(image, name);

            (void)unused;
            if (object == NULL) {
                Platform_Stop("The data file %s has the object %s:%s, and this program does not have it.", file->name,
                              image, name);
            }
            if (strcmp(object->tag, file->group) != 0) {
                Platform_Stop("The data file %s has the object %s:%s. It must be in the group %s.", file->name, image,
                              name, object->tag);
            }
        }
    }
}

/* Read each JSON file of the folder. A file that is no group of this program stops it: its
   objects are not in the program. */
static void ReadFolder(void)
{
    struct dirent *entry;
    DIR *folder;
    size_t i;

    folder = opendir(sFolder);
    if (folder == NULL) {
        Platform_Stop("The program cannot open the data folder %s: %s.", sFolder, strerror(errno));
    }
    while ((entry = readdir(folder)) != NULL) {
        size_t length = strlen(entry->d_name);

        if (length < 5 || strcmp(entry->d_name + length - 5, ".json") != 0) {
            continue;
        }
        for (i = 0; i < gGame->group_count && strcmp(sFiles[i].name, entry->d_name) != 0; i++) {
        }
        if (i == gGame->group_count) {
            Platform_Stop("The data folder has the file %s, and this program does not use it. Make the data files again.",
                          entry->d_name);
        }
        sFiles[i].root = Parse(sFiles[i].name);
    }
    closedir(folder);
}

/* ------------------------------------------------------------ references */

/* Split "image:name". With no image, the image is that of the file. */
static const char *SplitImage(const Place *place, const char *text, const char *own, char *image, size_t size)
{
    const char *colon = strchr(text, ':');
    size_t length = colon != NULL ? (size_t)(colon - text) : strlen(own);

    if (length >= size) {
        Bad(place, "The reference %s has a wrong image.", text);
    }
    memcpy(image, colon != NULL ? text : own, length);
    image[length] = 0;
    return colon != NULL ? colon + 1 : text;
}

/* The host address of a reference like "gBox[2].w" or "exe:gMode". */
static void *FindObject(const Place *place, const DataTable *table, const char *text)
{
    char image[16];
    const char *s = SplitImage(place, text, table->image, image, sizeof image);
    size_t i, length = strcspn(s, "[.");
    const DataObject *object = NULL;
    const DataType *type;
    char *at;

    for (i = 0; i < table->object_count && object == NULL; i++) {
        const DataObject *other = &table->objects[i];

        if (strlen(other->name) == length && memcmp(other->name, s, length) == 0 && strcmp(other->image, image) == 0) {
            object = other;
        }
    }
    if (object == NULL) {
        Bad(place, "The reference %s goes to an object that this program does not have.", text);
    }
    object = Data_FullObject(object); /* a declaration can have no length */
    type = object->type;
    at = object->address;
    for (s += length; *s != 0;) {
        if (*s == '[') {
            size_t index = 0;
            const char *digit = ++s;

            while (*s >= '0' && *s <= '9' && index < 0x1000000) {
                index = index * 10 + (size_t)(*s++ - '0');
            }
            if (s == digit || *s != ']') {
                Bad(place, "The reference %s has a wrong index.", text);
            }
            s++;
            if ((type->kind != DATA_ARRAY && type->kind != DATA_TEXT) || index >= type->count) {
                Bad(place, "The reference %s goes to an element that is not there.", text);
            }
            type = type->elem;
            at += index * type->size;
        } else if (*s == '.') {
            length = strcspn(++s, "[.");
            for (i = 0; type->kind == DATA_STRUCT && i < type->count; i++) {
                if (strlen(type->fields[i].name) == length && memcmp(type->fields[i].name, s, length) == 0) {
                    break;
                }
            }
            if (type->kind != DATA_STRUCT || i == type->count || type->fields[i].set != NULL) {
                Bad(place, "The reference %s goes to a member that is not there.", text);
            }
            at += type->fields[i].offset;
            type = type->fields[i].type;
            s += length;
        } else {
            Bad(place, "The reference %s is not correct.", text);
        }
    }
    return at;
}

static void (*FindFunction(const Place *place, const DataTable *table, const char *text))(void)
{
    char image[16];
    const char *name = SplitImage(place, text, table->image, image, sizeof image);
    size_t i;

    for (i = 0; i < table->function_count; i++) {
        if (strcmp(table->functions[i].name, name) == 0 && strcmp(table->functions[i].image, image) == 0) {
            return table->functions[i].address;
        }
    }
    Bad(place, "The reference %s goes to a function that this program does not have.", text);
}

static void *FindFixed(const Place *place, const char *text)
{
    static const char start[] = "PS1_ADDR(0x";
    const char *s = text + sizeof start - 1;
    unsigned int address = 0;
    void *memory;
    int i;

    if (strncmp(text, start, sizeof start - 1) != 0) {
        Bad(place, "%s is not a fixed PS1 address.", text);
    }
    for (i = 0; i < 8; i++, s++) {
        int digit = *s >= '0' && *s <= '9' ? *s - '0' : *s >= 'A' && *s <= 'F' ? *s - 'A' + 10 : -1;

        if (digit < 0) {
            Bad(place, "%s is not a fixed PS1 address.", text);
        }
        address = address << 4 | (unsigned int)digit;
    }
    if (strcmp(s, ")") != 0) {
        Bad(place, "%s is not a fixed PS1 address.", text);
    }
    memory = Ps1_FindAddress(address);
    if (memory == NULL) {
        Bad(place, "The native build has no memory for %s.", text);
    }
    return memory;
}

/* ------------------------------------------------------ to check and fill */

static void CheckRange(const Place *place, const DataType *type, Json *value)
{
    int bits = (int)(type->kind == DATA_INT || type->kind == DATA_UINT ? type->size * 8 : type->count);
    int is_signed = type->kind == DATA_INT || type->kind == DATA_INT_BITS;
    long long low = is_signed ? -(1LL << (bits - 1)) : 0;
    long long high = (1LL << (is_signed ? bits - 1 : bits)) - 1;
    long long number;

    if (!json_object_is_type(value, json_type_int)) {
        Bad(place, "The value is not an integer.");
    }
    number = json_object_get_int64(value); /* a larger number gives the limit of 64 bits */
    if (number < low || number > high) {
        Bad(place, "The number does not fit its type of %d bits.", bits);
    }
}

/*
 * Check VALUE against TYPE. If WRITE is 1, also write it to AT. Data_Open has WRITE 0
 * for all objects, so all checks are complete before the first write.
 */
static void Fill(const Place *place, const DataTable *table, const DataType *type, char *at, Json *value, int write)
{
    switch (type->kind) {
    case DATA_INT:
    case DATA_UINT: {
        long long number;

        CheckRange(place, type, value);
        number = json_object_get_int64(value);
        if (write) {
            memcpy(at, &number, type->size);
        }
        return;
    }
    case DATA_FLOAT: {
        double number;
        float small;

        if (!json_object_is_type(value, json_type_double)) {
            Bad(place, "The value is not a number with a decimal point or an exponent.");
        }
        number = json_object_get_double(value);
        if (type->size != sizeof small || !(number >= -FLT_MAX && number <= FLT_MAX)) {
            Bad(place, "The number does not fit a float.");
        }
        small = (float)number;
        if (write) {
            memcpy(at, &small, sizeof small);
        }
        return;
    }
    case DATA_PTR:
    case DATA_FUNC:
    case DATA_PS1_ADDR: {
        const char *text = json_object_get_string(value); /* null for the value null */
        void *pointer = NULL;

        if (value != NULL && (!json_object_is_type(value, json_type_string)
                              || strlen(text) != (size_t)json_object_get_string_len(value))) {
            Bad(place, "The value is not a reference.");
        }
        if (type->size != sizeof pointer) {
            Bad(place, "The program has a pointer of a wrong size. This is an error of the build.");
        }
        if (value != NULL && type->kind == DATA_FUNC) {
            void (*function)(void) = FindFunction(place, table, text);

            memcpy(&pointer, &function, sizeof pointer);
        } else if (value != NULL) {
            pointer = type->kind == DATA_PTR ? FindObject(place, table, text) : FindFixed(place, text);
        }
        if (write) {
            memcpy(at, &pointer, sizeof pointer);
        }
        return;
    }
    case DATA_TEXT: {
        unsigned short *codes;
        const char *problem;
        size_t byte;

        if (!json_object_is_type(value, json_type_string)) {
            Bad(place, "The value is not text.");
        }
        codes = Memory(type->count * sizeof *codes);
        problem = Text_ToCodes(json_object_get_string(value), (size_t)json_object_get_string_len(value), codes,
                               type->count, &byte);
        if (problem != NULL) {
            Bad(place, "The text is wrong at byte %lu. %s", (unsigned long)byte, problem);
        }
        if (write) {
            memcpy(at, codes, type->count * sizeof *codes);
        }
        free(codes);
        return;
    }
    case DATA_ARRAY: {
        Place element = { place, NULL, 0, NULL, NULL };

        if (!json_object_is_type(value, json_type_array) || json_object_array_length(value) != type->count) {
            Bad(place, "The value is not an array of %lu elements.", (unsigned long)type->count);
        }
        for (; element.index < type->count; element.index++) {
            Fill(&element, table, type->elem, at + element.index * type->elem->size,
                 json_object_array_get_idx(value, element.index), write);
        }
        return;
    }
    case DATA_STRUCT: {
        size_t i;

        if (!json_object_is_type(value, json_type_object)) {
            Bad(place, "The value is not a structure.");
        }
        json_object_object_foreach(value, name, unused) {
            (void)unused;
            for (i = 0; i < type->count && strcmp(type->fields[i].name, name) != 0; i++) {
            }
            if (i == type->count) {
                Bad(place, "The member %s is not in the program.", name);
            }
        }
        for (i = 0; i < type->count; i++) {
            const DataField *field = &type->fields[i];
            Place member = { place, field->name, 0, NULL, NULL };
            Json *part;

            if (!json_object_object_get_ex(value, field->name, &part)) {
                Bad(&member, "This member has no value.");
            }
            if (field->type->kind == DATA_INT_BITS || field->type->kind == DATA_UINT_BITS) {
                CheckRange(&member, field->type, part);
                if (write && !field->set(at, json_object_get_int64(part))) {
                    Bad(&member, "The bit field did not hold the number.");
                }
            } else {
                Fill(&member, table, field->type, at + field->offset, part, write);
            }
        }
        return;
    }
    case DATA_INT_BITS:
    case DATA_UINT_BITS:
    case DATA_OPAQUE:
        break;
    }
    Bad(place, "The program cannot fill this type. This is an error of the build.");
}

/* Check all objects of one table, or write them. */
static void FillTable(const DataTable *table, int write)
{
    size_t i, j;

    for (i = 0; i < table->object_count; i++) {
        const DataObject *object = &table->objects[i];
        Place place = { NULL, object->name, 0, NULL, table->image };
        Json *part, *objects, *row, *value;
        const char *text;

        if (!object->fill) {
            continue;
        }
        for (j = 0; j < gGame->group_count && strcmp(sFiles[j].group, object->tag) != 0; j++) {
        }
        if (j == gGame->group_count) {
            Platform_Stop("The object %s:%s has the group %s, and there is no such group. This is an error of the build.",
                          table->image, object->name, object->tag);
        }
        if (!json_object_object_get_ex(sFiles[j].images, table->image, &part)
            || !json_object_object_get_ex(part, "objects", &objects)
            || !json_object_object_get_ex(objects, object->name, &row)) {
            Platform_Stop("The data file %s has no value for the object %s:%s.", sFiles[j].name, table->image,
                          object->name);
        }
        place.file = &sFiles[j];
        text = TextMember(row, "layout");
        if (text == NULL || strcmp(text, object->layout) != 0) {
            Bad(&place, "Its type is not the type in this program. Make the data files again.");
        }
        if (!json_object_object_get_ex(row, "value", &value)) {
            Bad(&place, "It has no value.");
        }
        Fill(&place, table, object->type, object->address, value, write);
        if (write) {
            WdcNames_Fill(table->image, object);
        }
    }
}

void Data_Open(const char *folder)
{
    size_t i;

    sFolder = folder;
    sFiles = Memory(gGame->group_count * sizeof *sFiles);
    for (i = 0; i < gGame->group_count; i++) {
        sFiles[i].group = gGame->groups[i];
        sFiles[i].root = NULL;
        Data_GroupFile(gGame->groups[i], sFiles[i].name, sizeof sFiles[i].name);
    }
    ReadFolder();
    for (i = 0; i < gGame->group_count; i++) {
        if (sFiles[i].root == NULL) {
            Platform_Stop("The data folder %s does not have the file %s.", sFolder, sFiles[i].name);
        }
        CheckHead(&sFiles[i]);
        if (!json_object_object_get_ex(sFiles[i].root, "images", &sFiles[i].images)
            || !json_object_is_type(sFiles[i].images, json_type_object)) {
            BadFile(sFiles[i].name, "It has no images.");
        }
        CheckNames(&sFiles[i]);
    }
    /* Check each value of all images now, before the game starts. */
    for (i = 0; i < gGame->table_count; i++) {
        FillTable(gGame->tables[i], 0);
    }
}

void Data_FillImage(const char *image)
{
    size_t i, table_count = 0;

    if (sFiles == NULL) {
        Platform_Stop("The program has no folder with the game data.");
    }
    gDataFilling = image;
    for (i = 0; i < gGame->table_count; i++) {
        if (strcmp(gGame->tables[i]->image, image) == 0) {
            table_count++;
            FillTable(gGame->tables[i], 1);
        }
    }
    if (table_count == 0) {
        Platform_Stop("The program has no image with the name %s.", image);
    }
    gDataFilling = NULL;
}

#ifndef GENDATA_TABLE_H
#define GENDATA_TABLE_H
/*
 * The table of the disc-data objects of one C file, for a native loader.
 * `gendata.py table` writes the table. It has names, types and addresses of
 * objects, and no value from the disc. docs/native-data.md, "The contract of
 * the loader", tells what a loader must check and when it must stop.
 */
#include <stddef.h>

/* "format_version" in the data file must be equal to this number. */
#define DATA_FORMAT_VERSION 2

enum DataKind {
    DATA_INT,      /* a signed integer of `size` bytes */
    DATA_UINT,     /* an unsigned integer of `size` bytes */
    DATA_PTR,      /* a reference to an object or a part of one, or null */
    DATA_FUNC,     /* a reference to a function, or null */
    DATA_PS1_ADDR, /* a fixed PS1 address (include/ps1_addr.h), or null */
    DATA_ARRAY,    /* `count` elements of the type `elem` */
    DATA_TEXT,     /* `count` glyph codes of the type `elem`: text in the file */
    DATA_STRUCT,   /* `count` members, in `fields` */
    DATA_OPAQUE    /* a type that the generator cannot describe: a reference can
                      go only to its start, and `fill` is always 0 */
};

typedef struct DataType DataType;

typedef struct {
    const char *name;
    size_t offset;
    const DataType *type;
} DataField;

struct DataType {
    enum DataKind kind;
    size_t size;
    size_t count;
    const DataType *elem;
    const DataField *fields;
};

typedef struct {
    const char *image;  /* the image that has the object: "exe", "o1"... */
    const char *name;
    const char *tag;    /* the assumed purpose, or null if fill is 0 */
    const char *layout; /* must be equal to "layout" in the data file */
    void *address;
    const DataType *type;
    int fill; /* 1: the loader must fill it. 0: only a reference goes to it. */
} DataObject;

typedef struct {
    const char *image;
    const char *name;
    void (*address)(void);
} DataFunction;

typedef struct {
    int format_version;
    const char *disc;       /* "us" or "jp": "disc" in the data file */
    const char *image;      /* the image of the objects that the loader fills */
    const char *image_sha1; /* must be equal to "image_sha1" in the data file */
    const char *source;     /* the C file, "source" in the data file */
    const DataObject *objects;
    size_t object_count;
    const DataFunction *functions;
    size_t function_count;
} DataTable;

#endif

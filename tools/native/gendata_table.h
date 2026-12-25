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
#define DATA_FORMAT_VERSION 4

enum DataKind {
    DATA_INT,      /* a signed integer of `size` bytes */
    DATA_UINT,     /* an unsigned integer of `size` bytes */
    DATA_FLOAT,    /* a float of `size` bytes. The file has a decimal number: make a
                      double from it, and then the float. */
    DATA_INT_BITS,  /* a signed bit field of `count` bits, only as a member */
    DATA_UINT_BITS, /* an unsigned bit field of `count` bits, only as a member */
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

/* Write VALUE to one bit field of the structure at STRUCTURE. The result is 0
   if the bit field did not hold the value: then the loader must stop. */
typedef int (*DataSetBits)(void *structure, long long value);

/* Read one bit field of the structure at STRUCTURE. */
typedef long long (*DataGetBits)(const void *structure);

typedef struct {
    const char *name;
    size_t offset; /* 0 for a bit field: it has no address */
    const DataType *type;
    DataSetBits set; /* only for a bit field. If not, null. */
    DataGetBits get; /* the same */
    size_t ps1_offset; /* on the PS1. For a bit field: of the byte with its first bit. */
    int ps1_bit;       /* the place of the first bit of a bit field in that byte */
    int link;          /* 1: the low 24 bits are the link of a GPU packet (PS1_LINK) */
} DataField;

struct DataType {
    enum DataKind kind;
    size_t size;
    size_t count;
    const DataType *elem;
    const DataField *fields;
    size_t ps1_size; /* the size on the PS1. A pointer has 4 bytes there. */
    const char *id;     /* the type with its member names. A long one is a hash of them. */
    const char *target; /* only for DATA_PTR: the id of the type that it points to, or "void" */
};

typedef struct {
    const char *image;  /* the image that has the object: "exe", "o1"... */
    const char *name;
    const char *tag;    /* the assumed purpose, and so the group. Null if fill is 0 */
    const char *layout; /* must be equal to "layout" in the data file */
    void *address;
    const DataType *type;
    int fill; /* 1: the loader must fill it. 0: only a reference goes to it, or it
                 is BSS (gBssTables in data_load.h). */
    unsigned int ps1_address; /* on the disc of the table */
    const char *label;        /* the short name of the type: "type" in the data file */
} DataObject;

typedef struct {
    const char *image;
    const char *name;
    void (*address)(void);
    unsigned int ps1_address;
} DataFunction;

typedef struct {
    int format_version;
    const char *disc;       /* "us" or "jp": "disc" in the data file */
    const char *image;      /* the image of the objects that the loader fills */
    const char *image_sha1; /* must be equal to "image_sha1" in the data file */
    const char *source;     /* the C file */
    const DataObject *objects;
    size_t object_count;
    const DataFunction *functions;
    size_t function_count;
} DataTable;

#endif

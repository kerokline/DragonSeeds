#ifndef GENDATA_TABLE_H
#define GENDATA_TABLE_H
/*
 * The table of the disc-data objects of one C file, for a native loader
 * (docs/native-data.md). `gendata.py table` writes the table. It has names,
 * types and addresses of objects, and no value from the disc.
 */
#include <stddef.h>

enum DataKind {
    DATA_INT,   /* a signed integer of `size` bytes */
    DATA_UINT,  /* an unsigned integer of `size` bytes */
    DATA_PTR,   /* a reference to an object or a part of one, or null */
    DATA_FUNC,  /* a reference to a function, or null */
    DATA_ARRAY, /* `count` elements of the type `elem` */
    DATA_STRUCT /* `count` members, in `fields` */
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
    const char *name;
    const char *layout; /* must be equal to "layout" in the data file */
    void *address;
    const DataType *type;
    int fill; /* 1: the loader must fill it. 0: only a reference goes to it. */
} DataObject;

typedef struct {
    const char *name;
    void (*address)(void);
} DataFunction;

typedef struct {
    const char *source; /* the C file, "source" in the data file */
    const DataObject *objects;
    size_t object_count;
    const DataFunction *functions;
    size_t function_count;
} DataTable;

#endif

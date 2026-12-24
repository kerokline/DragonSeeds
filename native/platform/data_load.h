#ifndef DATA_LOAD_H
#define DATA_LOAD_H
/*
 * The data of the disc in the native program (docs/native-data.md, "The
 * contract of the loader").
 *
 * The program holds no game data. tools/native/nativedata.py makes the data
 * files, JSON, from the disc of the player. The functions here write the values
 * to the objects of the game. If a check is not true, they stop the program
 * with a message. They never leave an object with no value.
 */
#include "gendata_table.h"

/* tables.c, which tools/native/nativedata.py writes: one table for each data
   file of the game C, and the images in the order exe, cm, dm... */
extern const char gDataDisc[]; /* "us" or "jp" */
extern const DataTable *const gDataTables[];
extern const size_t gDataTableCount;
extern const char *const gDataImages[];
extern const size_t gDataImageCount;

/* The tables of the BSS files, and of all functions of the game. The loader does not
   fill them. state_file.c uses them. */
extern const DataTable *const gBssTables[];
extern const size_t gBssTableCount;
extern const DataTable *const gFunctionTables[];
extern const size_t gFunctionTableCount;

/* Set the folder of the data files. Call it one time, before the first fill.
   FOLDER must stay in memory. */
void Data_SetFolder(const char *folder);

/*
 * Give all objects of one image their values from the disc: "exe", "cm", "dm",
 * "o1", "sm", "tm", "vm" or "vs". The function reads and checks all data files
 * of the image before it writes to an object.
 *
 * Call it for "exe" before the main function of the game, and for an overlay
 * at each load of that overlay. A second call gives the first values again.
 */
void Data_FillImage(const char *image);

/* The image that Data_FillImage works on now, or null. */
extern const char *gDataFilling;

/*
 * The name of a data file, with no folder and no ".json": "job_o1_data" for
 * src/job/o1/data.c.
 */
void Data_FileStem(const DataTable *table, char *stem, size_t size);

/* The object that has the full type and length: the one that a table fills.
   If no table fills it, the result is OBJECT. */
const DataObject *Data_FullObject(const DataObject *object);

/*
 * The check of the loader: fill each image two times from the files in FOLDER,
 * then write each object from the memory of the program to a file in OUT.
 * `nativedata.py check` compares the two folders.
 */
void Data_Check(const char *folder, const char *out);

#endif

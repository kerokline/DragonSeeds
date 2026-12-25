#ifndef DATA_LOAD_H
#define DATA_LOAD_H
/*
 * The data of the disc in the native program (docs/native-data.md, "The
 * contract of the loader").
 *
 * The program holds no game data. data_make.c makes the data files, JSON, from the
 * disc of the player, and tools/native/nativedata.py makes the same files. The functions here write the values
 * to the objects of the game. If a check is not true, they stop the program
 * with a message. They never leave an object with no value.
 */
#include "gendata_table.h"
#include "text_codes.h"

/*
 * The game of one disc: the tables of its objects and functions. The program has one for
 * each disc, gGame_us and gGame_jp (tables.c, which tools/native/nativedata.py writes).
 */
typedef struct {
    const char *disc; /* "us" or "jp" */
    /* One table for each data*.c file of the game C. */
    const DataTable *const *tables;
    size_t table_count;
    /* The images in the order exe, cm, dm... */
    const char *const *images;
    size_t image_count;
    /* The groups of the objects: the tags of include/disc_tags.h that this game has. Each
       group has one data file, with the objects of all images. */
    const char *const *groups;
    size_t group_count;
    /* The tables of the BSS files, and of all functions of the game. The loader does not
       fill them. state_file.c uses them. */
    const DataTable *const *bss_tables;
    size_t bss_table_count;
    const DataTable *const *function_tables;
    size_t function_table_count;
    const TextMap *text;
} GameSet;

extern const GameSet gGame_us, gGame_jp;

/* The game of this run. main.c sets it one time, before all other functions here. */
extern const GameSet *gGame;

/*
 * Read all data files of FOLDER, and check each of them and each value. Call it one time,
 * before the first fill. The files stay in memory, so a later change of the folder has no
 * effect on the game. FOLDER must stay in memory.
 */
void Data_Open(const char *folder);

/*
 * Give all objects of one image their values from the disc: "exe", "cm", "dm",
 * "o1", "sm", "tm", "vm" or "vs".
 *
 * Call it for "exe" before the main function of the game, and for an overlay
 * at each load of that overlay. A second call gives the first values again.
 */
void Data_FillImage(const char *image);

/* The image that Data_FillImage works on now, or null. */
extern const char *gDataFilling;

/* The name of the data file of a group, with no folder: "text.json" for "TEXT". */
void Data_GroupFile(const char *group, char *name, size_t size);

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

#ifndef DATA_MAKE_H
#define DATA_MAKE_H
/*
 * To make the data files from the disc of the player (docs/native-data.md, "The data files
 * from the program").
 *
 * The files are the same, byte for byte, as those of `tools/native/nativedata.py json`. So
 * that tool is the check of this code. The player needs only the program and the disc.
 */

/* A function that gets the part of the work that is done: PART of ALL. */
typedef void (*MakeProgress)(int part, int all);

/*
 * Write one data file for each group of gGame to FOLDER, which must be there. The disc must be
 * open. The program stops if an image of the disc is not the one that it knows, or if it
 * cannot write a file.
 */
void Data_Make(const char *folder, MakeProgress progress);

/*
 * The build number of the data files: a hash of all that the files get from this program (the
 * objects, their types, the code map). A change of it means that old files are out of date.
 * TEXT gets 40 hexadecimal digits and a zero.
 */
void Data_BuildNumber(char *text);

#endif

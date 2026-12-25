#ifndef DISC_FILES_H
#define DISC_FILES_H
/*
 * The game files of the cache: the pictures, the models, the music, the voices and the movie of
 * the disc. With them, the game runs with no disc file (docs/native-data.md, "The game files").
 *
 * Most files are the same on the US disc and on the JP disc. They go in one folder that the two
 * discs use. The files that differ go in a folder of their own disc. The index has one line for
 * each file of the disc:
 *
 *     <sector> <size> file|stream|code shared|own <SHA-1> <path>
 *
 * - file:   the bytes of the file.
 * - stream: a file with sound sectors. Each sector has DISC_STREAM_SIZE bytes.
 * - code:   the exe or an overlay. The program has this code in C, so the cache has only the line.
 *
 * disc_image.c reads the index and the files.
 */

/* Read the open disc, and write the files and the index. PROGRESS gets the part that is done. A
   shared file that is there and correct does not change, so the other disc stays ready. */
void Files_Make(const char *index, const char *shared, const char *own, void (*progress)(int part, int all));

#endif

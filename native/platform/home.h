#ifndef HOME_H
#define HOME_H
/*
 * The home folder: the one folder that has all that the program writes for the player. The
 * check of the disc and the preparation of the game data are here too (docs/native-data.md,
 * "The home folder").
 *
 *     cache/ready.txt          the last disc that is ready: "us" or "jp"
 *     cache/<disc>/ready.txt   the build number of the data files of this disc
 *     cache/<disc>/data/       the data files
 *
 * The program can make all of cache/ again from the disc, so no backup needs it. The names agree
 * with the guide of RecompLauncher: that launcher gives its folder in RECOMPLAUNCHER_DATA.
 */

/* The exit codes of the preparation. PLATFORM_EXIT_NOT_READY (3) is for a stop of the game. */
#define HOME_EXIT_WRONG_DISC 20 /* the disc file is not one that the program can use */
#define HOME_EXIT_FAILED 24     /* the disc is correct, but the preparation stopped */

/* The home folder of a launcher (RECOMPLAUNCHER_DATA), or null. */
const char *Home_OfLauncher(void);

/*
 * Call it before Disc_Open. Each stop then gives a line for a launcher on the standard output,
 * and one of the exit codes above.
 */
void Home_StartPrepare(void);

/* Compare the whole open disc with the dump that docs/discs.md names. The program stops if it is not the same. */
void Home_CheckDisc(void);

/*
 * Check the disc, and make its data files in HOME if they are not ready. The lines on the
 * standard output are "progress <0 to 1> <text>". The disc must be open and selected.
 */
void Home_Prepare(const char *home);

/* The folder with the data files of the selected disc. The program stops if they are not ready.
   The caller keeps the result, and does not free it. */
const char *Home_DataFolder(const char *home);

#endif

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
 *     cache/<disc>/files.txt   the index of the game files (disc_files.h)
 *     cache/<disc>/files/      the game files that only this disc has
 *     cache/shared/files/      the game files that the two discs have
 *     saves/                   the saves of the player, one file for each (card_file.h)
 *     settings.txt             the settings of the player (settings.h)
 *     track-names.txt          the names that the player gave to the music (tracks.h)
 *
 * The program can make all of cache/ again from the disc, so no backup needs it. The names agree
 * with the guide of RecompLauncher: that launcher gives its folder in RECOMPLAUNCHER_DATA.
 */

/* The exit codes of the preparation and of the check of its result. PLATFORM_EXIT_NOT_READY (3) is for a stop of the game. */
#define HOME_EXIT_NOT_READY 23  /* the game cannot start, because its data is not ready */
#define HOME_EXIT_WRONG_DISC 20 /* the disc file is not one that the program can use */
#define HOME_EXIT_FAILED 24     /* the disc is correct, but the preparation stopped */

/*
 * The home folder when no option gives one: the folder of a launcher (RECOMPLAUNCHER_DATA), or
 * the folder of this user. That is %APPDATA%\DragonSeeds on Windows. On other systems it is
 * $XDG_DATA_HOME/dragon-seeds, or ~/.local/share/dragon-seeds. The result is null if the host
 * does not tell the folder of the user. The function makes no folder.
 */
const char *Home_Default(void);

/* Make a folder and each folder around it. A folder that is there is correct. */
void Home_MakeFolder(const char *folder);

/* The folder of the saves. The function makes it if it is not there. The caller keeps the
   result, and does not free it. */
const char *Home_SavesFolder(const char *home);

/*
 * Call it before Disc_Open. Each stop then gives a line for a launcher on the standard output,
 * and one of the exit codes above.
 */
void Home_StartPrepare(void);

/* Compare the whole open disc with the dump that docs/discs.md names. The program stops if it is not the same. */
void Home_CheckDisc(void);

/*
 * Check the disc, and make its data files and its game files in HOME if they are not ready. The lines on the
 * standard output are "progress <0 to 1> <text>". The disc must be open and selected.
 */
void Home_Prepare(const char *home);

/* The folder with the data files of the selected disc. If they are not ready, the program stops
   with HOME_EXIT_NOT_READY. The caller keeps the result, and does not free it. */
const char *Home_DataFolder(const char *home);

/* Open the game files of the selected disc, in place of a disc file. Call Home_DataFolder first. */
void Home_OpenFiles(const char *home);

/* The last disc that is ready, "us" or "jp", or null if there is none. */
const char *Home_LastDisc(const char *home);

/* 1 if a preparation of the disc NAME ("us" or "jp") ended with no error. After an update of the
   program, the data can need a new preparation (HOME_EXIT_NOT_READY). */
int Home_WasPrepared(const char *home, const char *name);

#endif

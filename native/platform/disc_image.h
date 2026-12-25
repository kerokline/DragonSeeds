#ifndef DISC_IMAGE_H
#define DISC_IMAGE_H
/*
 * The disc of the player: a .cue file with its .bin file, or the .bin file alone.
 *
 * The two discs of Dragon Seeds have one data track with raw sectors of 2352
 * bytes (docs/discs.md). A function here that finds a fault in the dump stops the
 * program with a message. The program never writes to a dump.
 *
 * Disc_OpenFiles gives the same disc from the files of the cache (disc_files.h). The
 * other functions do not change: each sector has the same number and the same data.
 */

/* The bytes of a sector that hold data. */
#define DISC_SECTOR_SIZE 2048

/* The position 00:00:00 is this number of sectors before sector 0. */
#define DISC_START_GAP 150

typedef struct {
    int sector;
    unsigned int size;
    char name[16];
} DiscFile;

/* Open a dump. Call it one time, before the game starts. */
void Disc_Open(const char *path);

/*
 * Open the files of the cache in place of a dump. INDEX is the list of the files. SHARED is
 * the folder of the files that the two discs have, and OWN is the folder of this disc.
 */
void Disc_OpenFiles(const char *index, const char *shared, const char *own);

/* 1 if INDEX is correct and each of its files is there with its size. */
int Disc_FilesAreComplete(const char *index, const char *shared, const char *own);

/* 1 if a disc is open. */
int Disc_IsOpen(void);

/* 1 if Disc_OpenFiles was called. The files with the code of the game are then all zeros. */
int Disc_IsCache(void);

int Disc_SectorCount(void);

/* The bit of the submode for a sector with sound (XA). It has no data for the game. */
#define DISC_SUBMODE_AUDIO 0x04

/* The bytes of a whole sector, and the place of its data and of its submode there. */
#define DISC_RAW_SIZE 2352
#define DISC_RAW_DATA 24 /* after 12 bytes of sync, 4 of header and 8 of subheader */
#define DISC_RAW_FILE 16
#define DISC_RAW_CHANNEL 17
#define DISC_RAW_SUBMODE 18

/* A stream in the cache has each sector from its subheader to its end. */
#define DISC_RAW_SUBHEADER 16
#define DISC_STREAM_SIZE (DISC_RAW_SIZE - DISC_RAW_SUBHEADER)

/* The first line of the index. Change the number when the form of the cache changes. */
#define DISC_INDEX_START "dragon-seeds-files 1"

/* The letters of LIBGPU. They are a part of the exe on the disc, and a file in the cache. */
#define DISC_FONT_FILE "\\FONT.BIN;1"

/* Read all bytes of one sector. */
void Disc_ReadRawSector(int sector, unsigned char *raw);

/* Read the data of one sector. The result is the submode, a byte of its subheader. */
int Disc_ReadSector(int sector, unsigned char *data);

/*
 * Find a file by its full path, as "\\FOLDER\\NAME.EXT;1". The result is 1, or 0 if
 * the file is not there. It has the limits of CdSearchFile of LIBCD: it reads one
 * sector of a folder and 64 entries of it, and compares 12 characters of a name.
 */
int Disc_FindFile(const char *path, DiscFile *file);

#endif

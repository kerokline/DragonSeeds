#ifndef DISC_IMAGE_H
#define DISC_IMAGE_H
/*
 * The disc of the player: a .cue file with its .bin file, or the .bin file alone.
 *
 * The two discs of Dragon Seeds have one data track with raw sectors of 2352
 * bytes (docs/discs.md). A function here that finds a fault in the dump stops the
 * program with a message. The program never writes to a dump.
 */

/* The bytes of a sector that hold data. */
#define DISC_SECTOR_SIZE 2048

/* The position 00:00:00 is this number of sectors before sector 0. */
#define DISC_START_GAP 150

/* The boot file tells which disc it is (docs/discs.md). */
#ifdef VERSION_JP
#define DISC_BOOT_FILE "\\SLPS_015.14;1"
#else
#define DISC_BOOT_FILE "\\SLUS_007.34;1"
#endif

typedef struct {
    int sector;
    unsigned int size;
    char name[16];
} DiscFile;

/* Open a dump. Call it one time, before the game starts. */
void Disc_Open(const char *path);

/* 1 if Disc_Open was called. */
int Disc_IsOpen(void);

int Disc_SectorCount(void);

/* The bit of the submode for a sector with sound (XA). It has no data for the game. */
#define DISC_SUBMODE_AUDIO 0x04

/* The bytes of a whole sector, and the place of its data and of its submode there. */
#define DISC_RAW_SIZE 2352
#define DISC_RAW_DATA 24 /* after 12 bytes of sync, 4 of header and 8 of subheader */
#define DISC_RAW_FILE 16
#define DISC_RAW_CHANNEL 17
#define DISC_RAW_SUBMODE 18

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

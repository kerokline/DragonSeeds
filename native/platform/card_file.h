#ifndef CARD_FILE_H
#define CARD_FILE_H
/*
 * The memory card files of the player: one file for each slot.
 *
 * A file is the plain image of a card: 1,024 sectors of 128 bytes, 131,072 bytes, with no
 * header. PCSX-Redux and most other emulators read and write the same file.
 *
 * The program works on a copy in memory. CardFile_Save puts the changes in the file, at the
 * end of each command of the game. It writes a second file, and then it gives that file the
 * name of the card. So the card file has the state before a command or the state after it,
 * also if the program stops in the middle.
 */
#include "common.h"

#define CARD_SLOTS 2
#define CARD_SECTORS 1024
#define CARD_SECTOR_SIZE 128
#define CARD_SIZE (CARD_SECTORS * CARD_SECTOR_SIZE)

/* Put the card of the file PATH in a slot. If there is no such file, the function makes one:
   an empty card that has its format. A file that is not a card stops the program, and the
   program does not change it. A folder where a save cannot work stops it too. */
void CardFile_Insert(int slot, const char *path);

/* 1 if the slot has a card. */
int CardFile_IsInserted(int slot);

/* The bytes of one sector in the copy. */
const u8 *CardFile_Sector(int slot, int sector);
void CardFile_Write(int slot, int sector, const u8 *data);

/* Put the changes in the file. With no change, it does nothing. If another program changed
   the file, the function stops the program and keeps the file. If the host does not let the
   program write, the function tries again for about one second. Then it asks the player. */
void CardFile_Save(int slot);

/* Make the image of an empty card that has its format: the same bytes as the BIOS writes. */
void CardFile_MakeEmpty(u8 *image);

/* The last byte of a directory sector: the other bytes with exclusive or. */
u8 CardFile_Checksum(const u8 *sector);

#endif

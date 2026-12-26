#ifndef CARD_BIOS_H
#define CARD_BIOS_H
/*
 * The memory card part of the BIOS: the driver, which moves one sector at a time, and the
 * file system on it (the device "bu"). Only LIBMCRD calls it.
 *
 * The driver looks at the two slots in turn, one in each vertical blank. So one sector needs
 * two vertical blanks. A function here starts its work or, if its comment tells so, waits for
 * the end of it: Clock_Step runs then.
 */
#include "common.h"

/* The event at the end of a command. LIBMCRD uses these numbers. */
enum { CARD_EVENT_END = 0, CARD_EVENT_ERROR = 1, CARD_EVENT_TIMEOUT = 2, CARD_EVENT_NEW = 4 };

/* The events have two sources: the file system, and the driver below it. */
enum { CARD_FROM_FILES, CARD_FROM_DRIVER };

typedef struct {
    char name[21];
    unsigned int state; /* 0x50: a file */
    int size;
    int sector; /* the first sector */
} CardFileInfo;

/* The work of one vertical blank. */
void CardBios_OnVBlank(void);

void CardBios_ClearEvents(void);
int CardBios_HasEvent(int source);
/* The event, or the sum of the events. It clears the events of the source. */
int CardBios_TakeEvent(int source);

/* The player removes the card of a slot (IS_OUT is 1), or puts it back. The slot must have a
   card. A card that comes back is new: it gets its power again. */
void CardBios_SetOut(int slot, int isOut);

/* _bu_init: read the directories of the two slots. It waits. */
void CardBios_Init(void);

/* _card_info: is there a card, and is it the same one? */
void CardBios_StartInfo(int slot);
/* _card_clear: a write that makes a new card known to the driver. */
void CardBios_StartClear(int slot);
/* _card_load: read the directory. */
void CardBios_StartLoad(int slot);

/* The function open for a file that is there. It uses the directory in memory, and it does
   not wait. The result is 0 if there is no such file. */
int CardBios_Open(int slot, const char *name);
void CardBios_Close(void);
/* Read or write SIZE bytes of the open file. The bytes must be in the file. */
void CardBios_StartRead(int offset, u8 *data, int size);
void CardBios_StartWrite(int offset, u8 *data, int size);

/* The functions of the BIOS that wait. The result is 1 if there was no error. */
int CardBios_Exists(int slot, const char *name);
int CardBios_Create(int slot, const char *name, int blocks);
int CardBios_Erase(int slot, const char *name);
void CardBios_Format(int slot);
/* firstfile waits, and nextfile does not. PATTERN is a start of a name, and "*" ends it. */
int CardBios_FirstFile(int slot, const char *pattern, CardFileInfo *info);
int CardBios_NextFile(int slot, CardFileInfo *info);

#endif

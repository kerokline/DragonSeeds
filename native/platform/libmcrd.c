/*
 * LIBMCRD: the memory card library.
 *
 * The behavior was read from the library code of the two discs (LIBMCRD and USERFUNC), and
 * compared with PCSX-Redux (tools/native/card_record.lua, tests/card_test.c). The BIOS part
 * below it is in card_bios.c.
 *
 * There are two kinds of functions:
 *
 * - Exist, Accept, ReadFile and WriteFile only start a command. The work goes on in slot 7 of
 *   the VBlank callbacks, and MemCardSync gives the result.
 * - CreateFile, DeleteFile, Format and GetDirentry wait for the end of their work. Frames go
 *   by then.
 *
 * The PS1 library also prints a message when it refuses a command. This one does not.
 *
 * The end of each command that writes puts the card in the file of the player. So that file
 * never has a part of a command (card_file.h).
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "card_bios.h"
#include "card_file.h"
#include "disc_version.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "libmcrd.h"
#include "platform.h"

void Psx_MemCardInit(int shared);
void Psx_MemCardStart(void);
void Psx__bu_init(void);
int Psx_MemCardExist(int channel);
int Psx_MemCardAccept(int channel);
int Psx_MemCardReadFile(int channel, const char *name, u8 *data, int offset, int size);
int Psx_MemCardWriteFile(int channel, const char *name, u8 *data, int offset, int size);
int Psx_MemCardSync(int mode, int *command, int *result);
int Psx_MemCardCreateFile(int channel, const char *name, int blocks);
int Psx_MemCardDeleteFile(int channel, const char *name);
int Psx_MemCardFormat(int channel);
int Psx_MemCardGetDirentry(int channel, const char *pattern, u8 *entries, int *count, int first, int most);

#define CARD_CALLBACK 7
#define NAME_SIZE 64

enum { COMMAND_NONE, COMMAND_EXIST, COMMAND_ACCEPT, COMMAND_READ_FILE, COMMAND_WRITE_FILE };

/* The results: McErr... of the library. */
enum {
    RESULT_GOOD = 0,
    RESULT_NO_CARD = 1,
    RESULT_NOT_VALID = 2,
    RESULT_NEW_CARD = 3,
    RESULT_NO_FORMAT = 4,
    RESULT_NO_FILE = 5,
    RESULT_FILE_EXISTS = 6,
    RESULT_CARD_FULL = 7
};
#define RESULT_BUSY (-1)

/* The number of times that the library tries each part. */
#define EXIST_TRIES 5
#define LOAD_TRIES 5
#define DATA_TRIES 4
#define WAIT_TRIES 4

/* One entry of the directory for the game: struct DIRENTRY, 0x28 bytes on the PS1. */
#define DIRENTRY_SIZE 0x28
#define DIRENTRY_NAME 20

/*
 * The work of a command is a stack of steps. Each vertical blank calls the step on top one
 * time. A step can put one more step on the stack, and it ends when its result is 1. The step
 * below it goes on in the next vertical blank.
 */
#define STACK_SIZE 4

typedef int (*CardStep)(int *state);

static struct {
    CardStep step;
    int state;
} sStack[STACK_SIZE];
static int sTop = -1;

static int sCommand;
static int sResult; /* of the command that is active */
static int sIsDone;
static int sLastCommand, sLastResult;
static int sChannel;           /* of the last command */
static int sIsKnown[CARD_SLOTS]; /* the game accepted the card in the slot */

/* The file of the command. */
static char sName[NAME_SIZE];
static u8 *sData;
static int sOffset, sSize;

static int sExistTries, sLoadTries, sDataTries;
static int sIsNewCard;

/* CHANNEL is 0x00 or 0x10. The other numbers are for a multitap, and no caller uses one. */
static int SlotOf(int channel)
{
    if (channel != 0x00 && channel != 0x10) {
        Platform_Stop("The game used the memory card channel 0x%X. This program has the slots 0x00 and 0x10.",
                      (unsigned int)channel);
    }
    return channel >> 4;
}

static int ResultOf(int event)
{
    switch (event) {
    case CARD_EVENT_END:
        return RESULT_GOOD;
    case CARD_EVENT_ERROR:
        return RESULT_NOT_VALID;
    case CARD_EVENT_TIMEOUT:
        return RESULT_NO_CARD;
    case CARD_EVENT_NEW:
        return RESULT_NEW_CARD;
    default:
        return event | 0x8000;
    }
}

/* ----------------------------------------------------------------------- the steps */

static void Push(CardStep step)
{
    if (sTop + 1 >= STACK_SIZE) {
        Platform_Stop("The memory card library has too many steps.");
    }
    sTop++;
    sStack[sTop].step = step;
    sStack[sTop].state = 0;
}

static int End(int result)
{
    sResult = result;
    return 1;
}

enum { EXIST_START, EXIST_ASK, EXIST_WAIT };

/* Ask the slot for its card. A card that the game did not accept yet is new. */
static int ExistStep(int *state)
{
    int slot = SlotOf(sChannel), event;

    if (*state != EXIST_WAIT) {
        if (*state == EXIST_START) {
            sExistTries = 0;
        }
        CardBios_ClearEvents();
        CardBios_StartInfo(slot);
        *state = EXIST_WAIT;
        return 0;
    }
    if (!CardBios_HasEvent(CARD_FROM_FILES)) {
        return 0;
    }
    event = CardBios_TakeEvent(CARD_FROM_FILES);
    if (event == CARD_EVENT_END) {
        return End(sIsKnown[slot] ? RESULT_GOOD : RESULT_NEW_CARD);
    }
    if (event == CARD_EVENT_NEW) {
        return End(RESULT_NEW_CARD);
    }
    if ((event == CARD_EVENT_ERROR || event == CARD_EVENT_TIMEOUT) && ++sExistTries < EXIST_TRIES) {
        *state = EXIST_ASK;
        return 0;
    }
    sIsKnown[slot] = 0;
    return End(ResultOf(event));
}

enum { ACCEPT_START, ACCEPT_EXIST, ACCEPT_CLEAR, ACCEPT_LOAD, ACCEPT_WAIT };

/* Accept a new card, and read its directory. */
static int AcceptStep(int *state)
{
    int slot = SlotOf(sChannel), event;

    switch (*state) {
    case ACCEPT_START:
        sIsNewCard = 0;
        sLoadTries = 0;
        Push(ExistStep);
        *state = ACCEPT_EXIST;
        return 0;
    case ACCEPT_EXIST:
        if (sResult == RESULT_GOOD) {
            *state = ACCEPT_LOAD;
            return 0;
        }
        if (sResult != RESULT_NEW_CARD) {
            return 1;
        }
        sIsNewCard = 1;
        sIsKnown[slot] = 1;
        CardBios_ClearEvents();
        CardBios_StartClear(slot);
        *state = ACCEPT_CLEAR;
        return 0;
    case ACCEPT_CLEAR:
        if (!CardBios_HasEvent(CARD_FROM_DRIVER)) {
            return 0;
        }
        /* fall through */
    case ACCEPT_LOAD:
        CardBios_ClearEvents();
        CardBios_StartLoad(slot);
        *state = ACCEPT_WAIT;
        return 0;
    default:
        if (!CardBios_HasEvent(CARD_FROM_FILES)) {
            return 0;
        }
        event = CardBios_TakeEvent(CARD_FROM_FILES);
        if (event == CARD_EVENT_END) {
            return End(sIsNewCard ? RESULT_NEW_CARD : RESULT_GOOD);
        }
        if ((event == CARD_EVENT_ERROR || event == CARD_EVENT_TIMEOUT || event == CARD_EVENT_NEW) &&
            ++sLoadTries < LOAD_TRIES) {
            *state = ACCEPT_LOAD;
            return 0;
        }
        return End(event == CARD_EVENT_NEW ? RESULT_NO_FORMAT : ResultOf(event));
    }
}

enum { DATA_START, DATA_WAIT, DATA_BEFORE_START };

/* The US library moves all the bytes with one call of the BIOS. The JP library calls the BIOS
   for each sector, and it needs more time. */
static int DataStep(int *state, void (*start)(int offset, u8 *data, int size))
{
    int size = Version_IsJp() ? CARD_SECTOR_SIZE : sSize;
    int event;

    if (*state == DATA_BEFORE_START) {
        *state = DATA_START;
        return 0;
    }
    if (*state == DATA_START) {
        CardBios_ClearEvents();
        start(sOffset, sData, size);
        *state = DATA_WAIT;
        return 0;
    }
    if (!CardBios_HasEvent(CARD_FROM_FILES)) {
        return 0;
    }
    event = CardBios_TakeEvent(CARD_FROM_FILES);
    if (event != CARD_EVENT_END) {
        if (++sDataTries < DATA_TRIES) {
            *state = DATA_START;
            return 0;
        }
        return End(ResultOf(event));
    }
    if (Version_IsJp()) {
        sDataTries = 0;
        sOffset += CARD_SECTOR_SIZE;
        sData += CARD_SECTOR_SIZE;
        sSize -= CARD_SECTOR_SIZE;
        if (sSize > 0) {
            *state = DATA_START;
            return 0;
        }
    }
    return End(RESULT_GOOD);
}

static int ReadStep(int *state)
{
    return DataStep(state, CardBios_StartRead);
}

static int WriteStep(int *state)
{
    return DataStep(state, CardBios_StartWrite);
}

enum { FILE_START, FILE_OPEN, FILE_CLOSE };

static int FileStep(int *state, CardStep step)
{
    switch (*state) {
    case FILE_START:
        Push(ExistStep);
        *state = FILE_OPEN;
        return 0;
    case FILE_OPEN:
        if (sResult != RESULT_GOOD) {
            return 1;
        }
        if (!CardBios_Open(SlotOf(sChannel), sName)) {
            return End(RESULT_NO_FILE);
        }
        sDataTries = 0;
        Push(step);
        if (step == WriteStep && !Version_IsJp()) {
            sStack[sTop].state = DATA_BEFORE_START; /* the US library writes one step later */
        }
        *state = FILE_CLOSE;
        return 0;
    default:
        CardBios_Close();
        return 1;
    }
}

static int ReadFileStep(int *state)
{
    return FileStep(state, ReadStep);
}

static int WriteFileStep(int *state)
{
    return FileStep(state, WriteStep);
}

/* -------------------------------------------------------------------- the commands */

void Card_GetState(int *command, int *result, int *isDone)
{
    *command = sCommand;
    *result = sResult;
    *isDone = sIsDone;
}

static void OnVBlank(void)
{
    CardBios_OnVBlank();
    if (sTop < 0) {
        return;
    }
    if (sStack[sTop].step(&sStack[sTop].state)) {
        sTop--;
    }
    if (sTop >= 0) {
        return;
    }
    if (sCommand == COMMAND_WRITE_FILE) {
        CardFile_Save(SlotOf(sChannel));
    }
    sIsDone = 1;
    sLastCommand = sCommand;
    sLastResult = sResult;
    sCommand = COMMAND_NONE;
    sResult = 0;
}

static int Start(int command, int channel, CardStep step)
{
    SlotOf(channel);
    if (sCommand != COMMAND_NONE) {
        return 0; /* another command is active */
    }
    sCommand = command;
    sResult = 0;
    sIsDone = 0;
    sChannel = channel;
    Push(step);
    return 1;
}

/* SHARED is 1 if the pads and the cards use one driver. LIBPAD does it here. The driver of the
   BIOS starts here, and it reads the two cards. */
void Psx_MemCardInit(int shared)
{
    (void)shared;
    memset(sIsKnown, 0, sizeof(sIsKnown));
    /* The first look at a slot comes one vertical blank later than the driver alone gives. The
       reason is not known. The four records from PCSX-Redux have it (US and JP). */
    Clock_Step();
    Clock_SetCallback(CARD_CALLBACK, CardBios_OnVBlank);
    CardBios_Init();
}

void Psx_MemCardStart(void)
{
    sTop = -1;
    sCommand = COMMAND_NONE;
    sResult = 0;
    sIsDone = 0;
    CardBios_Close();
    Clock_SetCallback(CARD_CALLBACK, OnVBlank);
}

/* The start of the file system of the cards. The game calls it one more time. */
void Psx__bu_init(void)
{
    CardBios_Init();
}

int Psx_MemCardExist(int channel)
{
    return Start(COMMAND_EXIST, channel, ExistStep);
}

int Psx_MemCardAccept(int channel)
{
    return Start(COMMAND_ACCEPT, channel, AcceptStep);
}

static int StartFile(int command, int channel, const char *name, u8 *data, int offset, int size, CardStep step)
{
    /* A caller with a wrong prototype gives only the low half of the address. The program and
       its data are above 4 GB. */
    if (sizeof(data) > 4 && (uintptr_t)data <= 0xFFFFFFFFu) {
        Platform_Stop("The game gave a cut address for the data of a memory card file. "
                      "Card_Update (src/main/80017F34.c) must keep each pointer at its full size.");
    }
    if (sCommand != COMMAND_NONE || offset % CARD_SECTOR_SIZE != 0 || size % CARD_SECTOR_SIZE != 0) {
        return 0;
    }
    if (strlen(name) >= sizeof(sName)) {
        Platform_Stop("The name of a file on the memory card is too long.");
    }
    strcpy(sName, name);
    sData = data;
    sOffset = offset;
    sSize = size;
    return Start(command, channel, step);
}

/* The result is 0 if a command is active, or if OFFSET or SIZE is not a multiple of 128. */
int Psx_MemCardReadFile(int channel, const char *name, u8 *data, int offset, int size)
{
    return StartFile(COMMAND_READ_FILE, channel, name, data, offset, size, ReadFileStep);
}

int Psx_MemCardWriteFile(int channel, const char *name, u8 *data, int offset, int size)
{
    return StartFile(COMMAND_WRITE_FILE, channel, name, data, offset, size, WriteFileStep);
}

/* MODE 0 waits for the end of the command. The result is 1 at the end of a command, 0 while
   it is active, and -1 if there is none. */
int Psx_MemCardSync(int mode, int *command, int *result)
{
    if (sCommand == COMMAND_NONE && !sIsDone) {
        return -1;
    }
    while (mode == 0 && !sIsDone) {
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game waited for a memory card while the interrupts were off.");
        }
        Clock_Step();
    }
    if (command != NULL) {
        *command = sIsDone ? sLastCommand : sCommand;
    }
    if (result != NULL) {
        *result = sIsDone ? sLastResult : sResult;
    }
    if (!sIsDone) {
        return 0;
    }
    sIsDone = 0;
    return 1;
}

/* -------------------------------------------------------------- the calls that wait */

/* The library does this when one of the functions below fails. The card can be new, and then
   the function tries again. */
static int AcceptAndWait(int channel)
{
    int result;

    Start(COMMAND_ACCEPT, channel, AcceptStep);
    Psx_MemCardSync(0, NULL, &result);
    return result;
}

/* The start of each function below. The library marks the card of the last command as known,
   and not the card of this call. */
static int StartWait(int channel)
{
    SlotOf(channel);
    if (sCommand != COMMAND_NONE) {
        return 0;
    }
    sIsKnown[SlotOf(sChannel)] = 1;
    return 1;
}

/* Is it useful to try again? */
static int CanTryAgain(int result, int *tries)
{
    return result == RESULT_NEW_CARD || (result == RESULT_NOT_VALID && ++*tries < WAIT_TRIES);
}

/* Make a file of BLOCKS blocks of 0x2000 bytes. */
int Psx_MemCardCreateFile(int channel, const char *name, int blocks)
{
    int slot = SlotOf(channel), tries = 0, result;

    if (!StartWait(channel)) {
        return RESULT_BUSY;
    }
    if (CardBios_Exists(slot, name)) {
        return RESULT_FILE_EXISTS;
    }
    while (!CardBios_Create(slot, name, blocks)) {
        result = AcceptAndWait(channel);
        if (!CanTryAgain(result, &tries)) {
            return result == RESULT_GOOD ? RESULT_CARD_FULL : result;
        }
    }
    CardFile_Save(slot);
    return RESULT_GOOD;
}

int Psx_MemCardDeleteFile(int channel, const char *name)
{
    int slot = SlotOf(channel), tries = 0, result;

    if (!StartWait(channel)) {
        return RESULT_BUSY;
    }
    while (!CardBios_Erase(slot, name)) {
        result = AcceptAndWait(channel);
        if (!CanTryAgain(result, &tries)) {
            return result == RESULT_GOOD ? RESULT_NO_FILE : result;
        }
    }
    CardFile_Save(slot);
    return RESULT_GOOD;
}

/* It deletes all the files. */
int Psx_MemCardFormat(int channel)
{
    int slot = SlotOf(channel);

    if (!StartWait(channel)) {
        return RESULT_BUSY;
    }
    CardBios_ClearEvents();
    CardBios_Format(slot);
    CardFile_Save(slot);
    return ResultOf(CardBios_TakeEvent(CARD_FROM_DRIVER));
}

static void PutNumber(u8 *place, unsigned int value)
{
    place[0] = (u8)value;
    place[1] = (u8)(value >> 8);
    place[2] = (u8)(value >> 16);
    place[3] = (u8)(value >> 24);
}

/* The structure of the PS1. Its pointer to the next entry has 4 bytes, and the BIOS does not
   set it. Here it is 0. */
static void PutEntry(u8 *entry, const CardFileInfo *info)
{
    memset(entry, 0, DIRENTRY_SIZE);
    memcpy(entry, info->name, DIRENTRY_NAME);
    PutNumber(entry + 0x14, info->state);
    PutNumber(entry + 0x18, (unsigned int)info->size);
    PutNumber(entry + 0x20, (unsigned int)info->sector);
}

/* Give the files FIRST to FIRST + MOST - 1 that agree with PATTERN. ENTRIES can be null. */
int Psx_MemCardGetDirentry(int channel, const char *pattern, u8 *entries, int *count, int first, int most)
{
    int slot = SlotOf(channel), tries = 0, copied = 0, i;
    CardFileInfo info;

    if (!StartWait(channel)) {
        return RESULT_BUSY;
    }
    for (i = 0; i < first + most; i++) {
        int isFound = i > 0 && CardBios_NextFile(slot, &info);

        while (i == 0 && !isFound) {
            int event;

            CardBios_ClearEvents();
            isFound = CardBios_FirstFile(slot, pattern, &info);
            if (isFound) {
                break;
            }
            event = CardBios_TakeEvent(CARD_FROM_DRIVER);
            if (event == CARD_EVENT_END) {
                if (Version_IsJp()) {
                    /* The card has no file. The JP library reads the directory then, and it does
                       not set COUNT. */
                    return AcceptAndWait(channel);
                }
                break;
            }
            if (++tries >= WAIT_TRIES) {
                return AcceptAndWait(channel);
            }
        }
        if (!isFound) {
            break;
        }
        if (i >= first && entries != NULL) {
            PutEntry(entries + copied * DIRENTRY_SIZE, &info);
            copied++;
        }
    }
    if (count != NULL) {
        *count = copied;
    }
    return 0;
}

/*
 * LIBMCRD, and the start of the card driver of the BIOS, for slots with no memory card.
 *
 * The behavior was read from the library code of the two discs (LIBMCRD and USERFUNC). The
 * functions that find a card are complete for an empty slot. The functions that read or
 * write a card are not ready (psyq_not_ready.c).
 *
 * A command only starts here. The work goes on in slot 7 of the VBlank callbacks, and
 * MemCardSync gives the result.
 */
#include <stddef.h>

#include "frame_clock.h"
#include "libmcrd.h"

void Psx_MemCardInit(int shared);
void Psx_MemCardStart(void);
void Psx__bu_init(void);
int Psx_MemCardExist(int channel);
int Psx_MemCardAccept(int channel);
int Psx_MemCardSync(int mode, int *command, int *result);

#define CARD_CALLBACK 7

#define COMMAND_NONE 0
#define COMMAND_EXIST 1
#define COMMAND_ACCEPT 2

#define RESULT_NO_CARD 1 /* McErrCardNotExist */

/* The library asks an empty slot 5 times, and each time needs 3 vertical blanks. Measured in
   PCSX-Redux on the two discs (tools/native/pad_record.lua), not on a real PS1. There the
   test sometimes needs one vertical blank more, because the BIOS measures its time from the
   place in the frame where the game calls it. This program always uses the smaller number. */
#define EXIST_BLANKS (5 * 3)
/* MemCardAccept starts the same test one vertical blank later. It has the result at the end
   of the test, and it ends in the next vertical blank. */
#define ACCEPT_BLANKS (1 + EXIST_BLANKS + 1)

static int sCommand;
static int sResult; /* of the command that is active */
static int sBlanksLeft;
static int sIsDone;
static int sLastCommand, sLastResult;

void Card_GetState(int *command, int *result, int *isDone)
{
    *command = sCommand;
    *result = sResult;
    *isDone = sIsDone;
}

void Card_OnVBlank(void)
{
    if (sCommand == COMMAND_NONE) {
        return;
    }
    sBlanksLeft--;
    if (sBlanksLeft == 1 && sCommand == COMMAND_ACCEPT) {
        sResult = RESULT_NO_CARD;
    }
    if (sBlanksLeft > 0) {
        return;
    }
    sLastCommand = sCommand;
    sLastResult = RESULT_NO_CARD;
    sIsDone = 1;
    sCommand = COMMAND_NONE;
    sResult = 0;
}

static int Start(int command, int blanks)
{
    if (sCommand != COMMAND_NONE) {
        return 0; /* another command is active */
    }
    sCommand = command;
    sResult = 0;
    sBlanksLeft = blanks;
    sIsDone = 0;
    return 1;
}

/* 1 if the pads and the cards use one driver: LIBPAD does it here. */
void Psx_MemCardInit(int shared)
{
    (void)shared;
}

void Psx_MemCardStart(void)
{
    sCommand = COMMAND_NONE;
    sIsDone = 0;
    Clock_SetCallback(CARD_CALLBACK, Card_OnVBlank);
}

/* The start of the file system of the cards. There is no card, so it has nothing to read. */
void Psx__bu_init(void)
{
}

/* CHANNEL is 0x00 or 0x10. The slots are empty, so each one gives the same result. */
int Psx_MemCardExist(int channel)
{
    (void)channel;
    return Start(COMMAND_EXIST, EXIST_BLANKS);
}

/* The command for a card that the library does not know yet. It makes the test of
   MemCardExist first, and an empty slot ends it there. */
int Psx_MemCardAccept(int channel)
{
    (void)channel;
    return Start(COMMAND_ACCEPT, ACCEPT_BLANKS);
}

/* MODE 0 waits for the end of the command. The result is 1 at the end of a command, 0 while
   it is active, and -1 if there is none. */
int Psx_MemCardSync(int mode, int *command, int *result)
{
    if (sCommand == COMMAND_NONE && !sIsDone) {
        return -1;
    }
    while (mode == 0 && !sIsDone) {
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

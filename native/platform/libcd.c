/*
 * LIBCD and LIBDS: the CD drive, and the reads of files.
 *
 * The behavior was read from the library code of the two discs, and compared with a
 * record of the emulator (tools/native/files_record.lua).
 *
 * The time. A command is complete when its function returns. A read gives 150
 * sectors in one second at double speed, as the PS1 does, and Clock_Step counts the
 * time. The movement of the head takes no time here. The game waits for the end of
 * each read, so it sees no difference.
 *
 * LIBDS puts commands in a queue, and does one in a vertical blank. Only DsCommand and
 * DsPacket put a command there and return before it is complete. They are not ready
 * (psyq_not_ready.c), so the queue is always empty.
 */
#include <stddef.h>
#include <string.h>

#include "common.h"
#include "disc_image.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"

typedef struct {
    u8 minute, second, sector, track; /* BCD */
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

/* The commands that this file has. */
enum {
    COMMAND_NOP = 0x01,
    COMMAND_SETLOC = 0x02,
    COMMAND_PAUSE = 0x09,
    COMMAND_SETMODE = 0x0E,
    COMMAND_GET_TN = 0x13,
    COMMAND_GET_TD = 0x14,
    COMMAND_SEEK = 0x15
};

#define STATUS_MOTOR 0x02
#define STATUS_READ 0x20
#define MODE_DOUBLE_SPEED 0x80
#define MODE_SECTOR_SIZE 0x30 /* not 0: the read gives more than the 2048 bytes */

#define ANSWER_SIZE 8
#define SYNC_COMPLETE 2 /* CdlComplete */
#define STATUS_READY 1  /* DslReady */

#define SECTORS_IN_SECOND 75
#define FRAMES_IN_SECOND 60
#define READ_TIMEOUT 1200 /* vertical blanks */

/* The slot of LIBDS in the callbacks of the vertical blank. */
#define DS_CALLBACK_SLOT 0

int Psx_VSync(int mode);
void *Psx_ResetCallback(void);

CdlLOC *Psx_CdIntToPos(s32 sector, CdlLOC *position);
s32 Psx_CdPosToInt(const CdlLOC *position);
CdlLOC *Psx_DsIntToPos(s32 sector, CdlLOC *position);
s32 Psx_DsPosToInt(const CdlLOC *position);
s32 Psx_CdSync(s32 mode, u8 *result);
s32 Psx_CdControl(s32 command, const u8 *param, u8 *result);
s32 Psx_CdControlB(s32 command, const u8 *param, u8 *result);
s32 Psx_CdSearchFile(CdlFILE *file, const char *name);
s32 Psx_CdRead(s32 sectors, void *buffer, s32 mode);
s32 Psx_CdReadSync(s32 mode, u8 *result);
s32 Psx_DsInit(void);
s32 Psx_DsSetDebug(s32 level);
s32 Psx_DsControl(s32 command, const u8 *param, u8 *result);
s32 Psx_DsControlB(s32 command, const u8 *param, u8 *result);
s32 Psx_DsSystemStatus(void);
s32 Psx_DsGetToc(CdlLOC *toc);
void Psx_DsFlush(void);

/* The drive. */
static CdlLOC sPosition;
static u8 sMode;
static u8 sAnswer[ANSWER_SIZE];

/* The read. */
static s32 sLeft;        /* sectors */
static s32 sNext;        /* the next sector */
static u8 *sTarget;
static s32 sPart;        /* the part of a sector that went by, in 1/60 */
static s32 sReadStart;   /* the count of the vertical blanks */

static s32 sDebugLevel;

static u8 ToBcd(s32 value)
{
    return (u8)(value / 10 * 16 + value % 10);
}

static s32 FromBcd(u8 value)
{
    return (value >> 4) * 10 + (value & 0xF);
}

/* The functions do not change the byte for the track. */
CdlLOC *Psx_CdIntToPos(s32 sector, CdlLOC *position)
{
    s32 time = sector + DISC_START_GAP;

    position->sector = ToBcd(time % SECTORS_IN_SECOND);
    position->second = ToBcd(time / SECTORS_IN_SECOND % 60);
    position->minute = ToBcd(time / SECTORS_IN_SECOND / 60);
    return position;
}

s32 Psx_CdPosToInt(const CdlLOC *position)
{
    return (FromBcd(position->minute) * 60 + FromBcd(position->second)) * SECTORS_IN_SECOND +
           FromBcd(position->sector) - DISC_START_GAP;
}

CdlLOC *Psx_DsIntToPos(s32 sector, CdlLOC *position)
{
    return Psx_CdIntToPos(sector, position);
}

s32 Psx_DsPosToInt(const CdlLOC *position)
{
    return Psx_CdPosToInt(position);
}

/* The library function SetLoc: the place of the next seek or read. */
static void SetPosition(const u8 *param)
{
    memcpy(&sPosition, param, sizeof(sPosition));
}

/* Do one command, and put its answer in sAnswer. The first byte is the status. */
static void DoCommand(s32 command, const u8 *param)
{
    command &= 0xFF;
    if (!Disc_IsOpen()) {
        Platform_Stop("The game used the CD, but the program has no disc.");
    }
    if (sLeft > 0 && command != COMMAND_NOP) {
        Platform_Stop("The game gave the command 0x%02X to the CD before the end of a read. "
                      "The native build does not permit this.", (unsigned int)command);
    }
    if (param == NULL && (command == COMMAND_SETLOC || command == COMMAND_SETMODE || command == COMMAND_GET_TD)) {
        Platform_Stop("The game gave the command 0x%02X to the CD with no parameter.", (unsigned int)command);
    }
    memset(sAnswer, 0, sizeof(sAnswer));
    sAnswer[0] = sLeft > 0 ? STATUS_MOTOR | STATUS_READ : STATUS_MOTOR;
    switch (command) {
    case COMMAND_NOP:
    case COMMAND_PAUSE:
        break;
    case COMMAND_SETLOC:
        SetPosition(param);
        break;
    case COMMAND_SEEK:
        /* The library gives the position to the drive first, if there is one. */
        if (param != NULL) {
            SetPosition(param);
        }
        break;
    case COMMAND_SETMODE:
        sMode = param[0];
        break;
    case COMMAND_GET_TN:
        sAnswer[1] = 1; /* the first track and the last one: Disc_Open checks this */
        sAnswer[2] = 1;
        break;
    case COMMAND_GET_TD: {
        s32 track = FromBcd(param[0]);
        CdlLOC start;

        if (track > 1) {
            Platform_Stop("The game asked for the start of track %d. The disc has one track.", track);
        }
        /* Track 0 is the end of the disc. */
        Psx_CdIntToPos(track == 0 ? Disc_SectorCount() : 0, &start);
        sAnswer[1] = start.minute;
        sAnswer[2] = start.second;
        break;
    }
    default:
        Platform_Stop("The game gave the command 0x%02X to the CD. "
                      "The native build does not have this command yet.", (unsigned int)command);
    }
}

static s32 Control(s32 command, const u8 *param, u8 *result)
{
    DoCommand(command, param);
    if (result != NULL) {
        memcpy(result, sAnswer, sizeof(sAnswer));
    }
    return 1;
}

s32 Psx_CdControl(s32 command, const u8 *param, u8 *result)
{
    return Control(command, param, result);
}

/* This one waits until the command is complete. */
s32 Psx_CdControlB(s32 command, const u8 *param, u8 *result)
{
    return Control(command, param, result);
}

s32 Psx_DsControl(s32 command, const u8 *param, u8 *result)
{
    return Control(command, param, result);
}

s32 Psx_DsControlB(s32 command, const u8 *param, u8 *result)
{
    return Control(command, param, result);
}

/* The last command is always complete. */
s32 Psx_CdSync(s32 mode, u8 *result)
{
    (void)mode;
    if (result != NULL) {
        memcpy(result, sAnswer, sizeof(sAnswer));
    }
    return SYNC_COMPLETE;
}

/*
 * The library gives a pointer to its own copy of the entry, or null. The game compares
 * the result with 0 only, and declares it as an integer. So the result is 1 here.
 *
 * The bytes after the name are zero. On the PS1 they have no fixed value.
 */
s32 Psx_CdSearchFile(CdlFILE *file, const char *name)
{
    DiscFile found;

    if (sLeft > 0) {
        Platform_Stop("The game called CdSearchFile before the end of a read. "
                      "The native build does not permit this.");
    }
    if (!Disc_FindFile(name, &found)) {
        return 0;
    }
    file->pos.track = 0;
    Psx_CdIntToPos(found.sector, &file->pos);
    file->size = found.size;
    memcpy(file->name, found.name, sizeof(file->name));
    return 1;
}

/* One vertical blank goes by: the drive gives the sectors of that time. */
static void ReadSectors(void)
{
    if (sLeft == 0) {
        return;
    }
    sPart += sMode & MODE_DOUBLE_SPEED ? 2 * SECTORS_IN_SECOND : SECTORS_IN_SECOND;
    while (sPart >= FRAMES_IN_SECOND && sLeft > 0) {
        sPart -= FRAMES_IN_SECOND;
        Disc_ReadSector(sNext, sTarget);
        sNext++;
        sTarget += DISC_SECTOR_SIZE;
        sLeft--;
    }
}

/* Start to read at the last position. The result is 1, or 0 for no sectors. */
s32 Psx_CdRead(s32 sectors, void *buffer, s32 mode)
{
    if (!Disc_IsOpen()) {
        Platform_Stop("The game used the CD, but the program has no disc.");
    }
    if (sLeft > 0) {
        Platform_Stop("The game started a read before the end of the read before it. "
                      "The native build does not permit this.");
    }
    if (mode & MODE_SECTOR_SIZE) {
        Platform_Stop("The game called CdRead with the mode 0x%X. "
                      "The native build does not have this mode yet.", (unsigned int)mode);
    }
    sMode = (u8)mode;
    sReadStart = Psx_VSync(-1);
    if (sectors <= 0) {
        return 0;
    }
    sNext = Psx_CdPosToInt(&sPosition);
    sTarget = buffer;
    sPart = 0;
    sLeft = sectors;
    return 1;
}

/*
 * MODE 0: wait for the end of the read. MODE 1: do not wait.
 *
 * The result is the number of sectors that are left. It is -1 if the start of the last
 * read was more than 1,200 vertical blanks ago, also when that read is complete. The
 * library does the same.
 */
s32 Psx_CdReadSync(s32 mode, u8 *result)
{
    if (result != NULL) {
        Platform_Stop("The game called CdReadSync with a place for the answer. "
                      "The native build does not have this yet.");
    }
    for (;;) {
        if (Psx_VSync(-1) > sReadStart + READ_TIMEOUT) {
            /* The library stops a read that is too long. This one can start again. */
            sLeft = 0;
            return -1;
        }
        if (mode != 0 || sLeft == 0) {
            return sLeft;
        }
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game called CdReadSync while the interrupts were off. "
                          "The sectors that it waits for cannot come.");
        }
        Clock_Step();
    }
}

/* The library also starts the drive and sets the volume of the CD sound to the
   largest value. That volume is for the sound part. */
s32 Psx_DsInit(void)
{
    Psx_ResetCallback();
    memset(&sPosition, 0, sizeof(sPosition));
    memset(sAnswer, 0, sizeof(sAnswer));
    sMode = 0;
    sLeft = 0;
    Clock_SetCallback(DS_CALLBACK_SLOT, ReadSectors);
    return 1;
}

/* The level selects the messages that the library prints. There are none here. */
s32 Psx_DsSetDebug(s32 level)
{
    s32 before = sDebugLevel;

    sDebugLevel = level;
    return before;
}

/* The disc is always in the drive, and the queue is empty. */
s32 Psx_DsSystemStatus(void)
{
    return STATUS_READY;
}

/* Entry 0 is the end of the disc, and entry N is the start of track N. The result is
   the number of tracks. */
s32 Psx_DsGetToc(CdlLOC *toc)
{
    u8 track, answer[ANSWER_SIZE];

    for (track = 0; track <= 1; track++) {
        Control(COMMAND_GET_TD, &track, answer);
        toc[track].minute = answer[1];
        toc[track].second = answer[2];
        toc[track].sector = 0; /* the library does not write the last byte */
    }
    return 1;
}

/* The function removes all commands from the queue. The queue is empty. */
void Psx_DsFlush(void)
{
}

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
 * LIBDS has a queue of 8 commands. DsCommand and DsPacket put a command there and return
 * before it is complete. The drive gets the first command at once if no other command
 * waits. Here each command is complete at the next vertical blank. On the PS1 it is an
 * interrupt of the drive, at some time in that frame.
 *
 * The sound of the CD (XA). The drive goes through the sectors at the correct speed, and gives
 * those with the file and the channel of the filter to the decoder (xa.c). At double speed
 * (frame_clock.h), the drive then goes on only with the sound, so the player hears it at its normal
 * speed. A movie has its normal speed.
 */
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "cd_reads.h"
#include "common.h"
#include "disc_image.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"
#include "sound.h"
#include "sound_log.h"
#include "spu.h"
#include "xa.h"

typedef struct {
    u8 minute, second, sector, track; /* BCD */
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

/* The library gives the first byte of the result of a command, and the 8 bytes of its
   answer. */
typedef void (*DsCallback)(u8 status, sptr answer);

/* The commands that this file has. */
enum {
    COMMAND_NOP = 0x01,
    COMMAND_SETLOC = 0x02,
    COMMAND_PAUSE = 0x09,
    COMMAND_SETFILTER = 0x0D,
    COMMAND_SETMODE = 0x0E,
    COMMAND_GET_LOC_P = 0x11,
    COMMAND_GET_TN = 0x13,
    COMMAND_GET_TD = 0x14,
    COMMAND_SEEK = 0x15,
    COMMAND_READ_STREAM = 0x1B
};

#define STATUS_MOTOR 0x02
#define STATUS_READ 0x20
#define MODE_DOUBLE_SPEED 0x80
#define MODE_XA_SOUND 0x40
#define MODE_FILTER 0x08
#define MODE_SECTOR_SIZE 0x30 /* not 0: the read gives more than the 2048 bytes */

#define ANSWER_SIZE 8
#define SYNC_COMPLETE 2 /* CdlComplete */
#define STATUS_READY 1  /* DslReady */
#define STATUS_BUSY 2   /* DslBusy */

#define QUEUE_SIZE 8
#define SPEED_FRAMES 3 /* the library waits this time after a change of the speed */

#define SECTORS_IN_SECOND 75
#define FRAMES_IN_1000_SECONDS CLOCK_FRAMES_IN_1000_SECONDS
#define SECTORS_IN_1000_SECONDS (1000 * SECTORS_IN_SECOND)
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
s32 Psx_DsCommand(s32 command, const u8 *param, DsCallback callback, s32 retries);
s32 Psx_DsPacket(s32 mode, const CdlLOC *position, s32 command, DsCallback callback, s32 retries);
s32 Psx_DsMix(const u8 *volume);

/* The drive. */
static CdlLOC sPosition;
static u8 sMode;
static u8 sAnswer[ANSWER_SIZE];

/* The read. */
static s32 sLeft;        /* sectors */
static s32 sNext;        /* the next sector */
static u8 *sTarget;
static s32 sPart;        /* the part of a sector that went by, in 1/59826 */
static s32 sReadStart;   /* the count of the vertical blanks */

/* The current read, for the listener. */
static CdRead sRead;
static CdReadListener sReadStarts, sReadEnds;

/* The stream. */
static int sStreaming;
static CdStreamListener sStreamListener;
static int sSound; /* the stream is a sound: only the decoder gets its sectors */
static u8 sFilter[2]; /* the file and the channel of the sound */
static int sHasTarget; /* a position came after the last start of a read or a stream */

/* The queue of LIBDS. The commands of one packet have the same number. */
typedef struct {
    s32 number;
    u8 command;
    u8 hasParam;
    u8 isRefused; /* the drive gives an error for this one, and does nothing */
    u8 param[4];
    DsCallback callback;
} DsEntry;

static DsEntry sQueue[QUEUE_SIZE];
static s32 sQueueFirst;   /* the first command of the first packet */
static s32 sQueueLength;  /* with the complete commands of the first packet */
static s32 sQueueNext;    /* the complete commands of the first packet */
static s32 sLastNumber;
static u8 sLibraryMode;   /* the last mode that LIBDS knows */

/* What LIBDS waits for. */
static enum { WAIT_NONE, WAIT_COMMAND, WAIT_READ, WAIT_SPEED } sWait;
static s32 sWaitFrames; /* WAIT_SPEED */
static u8 sWaitAnswer[ANSWER_SIZE];

static s32 sDebugLevel;

void Cd_SetReadListeners(CdReadListener starts, CdReadListener ends)
{
    sReadStarts = starts;
    sReadEnds = ends;
}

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

static int IsBcd(u8 value)
{
    return (value & 0x0F) <= 9 && value <= 0x99;
}

/* The drive gives an error for a position that is not a time. */
static int IsPosition(const u8 *param)
{
    return IsBcd(param[0]) && IsBcd(param[1]) && IsBcd(param[2]) && FromBcd(param[1]) < 60 &&
           FromBcd(param[2]) < SECTORS_IN_SECOND;
}

/* The library function SetLoc: the place of the next seek or read. */
static void SetPosition(const u8 *param)
{
    if (!IsPosition(param)) {
        Platform_Stop("The game gave the CD the position %02X:%02X:%02X. This is not a time.", param[0], param[1],
                      param[2]);
    }
    memcpy(&sPosition, param, 3);
    sHasTarget = 1;
}

/* With no new position, the drive goes on from the place where it is. After a pause, that is
   the place of the pause. */
static void StartSound(void)
{
    if (sHasTarget) {
        sNext = Psx_CdPosToInt(&sPosition);
        sPart = 0;
    }
    sHasTarget = 0;
    sStreaming = 1;
    sSound = 1;
    Xa_Start();
    Sound_Log("the sound of the CD from the sector %d, channel %d", sNext, sFilter[1]);
}

/* The number of bytes that the drive takes with a command. */
static s32 ParamSize(s32 command)
{
    switch (command) {
    case COMMAND_SETLOC:
    case COMMAND_SEEK:
    case COMMAND_READ_STREAM: return 3;
    case COMMAND_SETFILTER: return 2;
    case COMMAND_SETMODE:
    case COMMAND_GET_TD: return 1;
    default: return 0;
    }
}

/* The library gives the position to the drive first for these, if there is one. */
static int TakesPosition(s32 command)
{
    return command == COMMAND_SEEK || command == COMMAND_READ_STREAM;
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
    if (param == NULL && (command == COMMAND_SETLOC || command == COMMAND_SETMODE || command == COMMAND_SETFILTER ||
                          command == COMMAND_GET_TD)) {
        Platform_Stop("The game gave the command 0x%02X to the CD with no parameter.", (unsigned int)command);
    }
    if (sStreaming && !sSound && command != COMMAND_NOP && command != COMMAND_PAUSE) {
        Platform_Stop("The game gave the command 0x%02X to the CD in a stream. "
                      "The native build does not permit this.", (unsigned int)command);
    }
    memset(sAnswer, 0, sizeof(sAnswer));
    sAnswer[0] = sLeft > 0 || sStreaming ? STATUS_MOTOR | STATUS_READ : STATUS_MOTOR;
    switch (command) {
    case COMMAND_NOP:
        break;
    case COMMAND_PAUSE:
        sStreaming = 0;
        sSound = 0;
        sAnswer[0] = STATUS_MOTOR; /* the drive answers again when it does not read */
        break;
    case COMMAND_SETFILTER:
        memcpy(sFilter, param, sizeof(sFilter));
        break;
    case COMMAND_GET_LOC_P: {
        CdlLOC place;

        sAnswer[0] = 1; /* the track and the index. This answer has no status */
        sAnswer[1] = 1;
        Psx_CdIntToPos(sNext - DISC_START_GAP, &place); /* from the start of the track */
        memcpy(&sAnswer[2], &place, 3);
        Psx_CdIntToPos(sNext, &place);
        memcpy(&sAnswer[5], &place, 3);
        break;
    }
    case COMMAND_READ_STREAM:
        if (param != NULL) {
            SetPosition(param);
        }
        if (!(sMode & MODE_XA_SOUND)) {
            Platform_Stop("The game started to read the CD with the mode 0x%02X. "
                          "The native build has this command only for sound.", sMode);
        }
        StartSound();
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

static void WaitForQueue(void);

static s32 Control(s32 command, const u8 *param, u8 *result)
{
    WaitForQueue();
    DoCommand(command, param);
    if ((command & 0xFF) == COMMAND_SETMODE) {
        sLibraryMode = param[0];
    }
    if (result != NULL) {
        memcpy(result, sAnswer, sizeof(sAnswer));
    }
    return 1;
}

/* ---- The queue of LIBDS ---- */

static DsEntry *QueueEntry(s32 at)
{
    return &sQueue[(sQueueFirst + at) % QUEUE_SIZE];
}

/* The function DS_cw: give the next command of the queue to the drive. */
static void SendNext(void)
{
    const DsEntry *entry = QueueEntry(sQueueNext);

    if (sWait != WAIT_NONE || sQueueLength == 0) {
        return;
    }
    if (entry->isRefused) {
        DoCommand(COMMAND_NOP, NULL); /* only the time of a command goes by */
    } else {
        DoCommand(entry->command, entry->hasParam ? entry->param : NULL);
    }
    memcpy(sWaitAnswer, sAnswer, sizeof(sWaitAnswer));
    sWait = WAIT_COMMAND;
}

/* The drive has done the command. The callback of a packet comes after its last one. */
static void EndCommand(void)
{
    DsEntry entry = *QueueEntry(sQueueNext);

    sWait = WAIT_NONE;
    if (entry.command == COMMAND_SETMODE) {
        if ((entry.param[0] ^ sLibraryMode) & MODE_DOUBLE_SPEED) {
            sWait = WAIT_SPEED;
            sWaitFrames = SPEED_FRAMES;
        }
        sLibraryMode = entry.param[0];
    } else if (entry.command == COMMAND_READ_STREAM) {
        sWait = WAIT_READ;
    }
    sQueueNext++;
    if (sQueueNext == sQueueLength || QueueEntry(sQueueNext)->number != entry.number) {
        if (entry.callback != NULL) {
            u8 answer[ANSWER_SIZE];

            memcpy(answer, sWaitAnswer, sizeof(answer));
            entry.callback(SYNC_COMPLETE, (sptr)answer);
        }
        /* The library removes the packet after the callback. */
        sQueueFirst = (sQueueFirst + sQueueNext) % QUEUE_SIZE;
        sQueueLength -= sQueueNext;
        sQueueNext = 0;
    }
    SendNext();
}

/* One vertical blank goes by for the queue. */
static void StepQueue(void)
{
    switch (sWait) {
    case WAIT_NONE: break;
    case WAIT_COMMAND: EndCommand(); return;
    case WAIT_READ: sWait = WAIT_NONE; break; /* the status of the drive tells that it reads */
    case WAIT_SPEED:
        if (--sWaitFrames == 0) {
            sWait = WAIT_NONE;
        }
        break;
    }
    SendNext();
}

/* A command that is complete when its function returns comes after the queue. */
static void WaitForQueue(void)
{
    while (sWait != WAIT_NONE || sQueueLength > 0) {
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game waited for the CD while the interrupts were off. "
                          "The end of the command cannot come.");
        }
        Clock_Step();
    }
}

static void Enqueue(s32 command, const u8 *param, DsCallback callback)
{
    DsEntry *entry = QueueEntry(sQueueLength);

    memset(entry, 0, sizeof(*entry));
    entry->number = sLastNumber;
    entry->command = (u8)command;
    entry->hasParam = param != NULL;
    if (param != NULL) {
        memcpy(entry->param, param, (size_t)ParamSize(command));
    }
    entry->callback = callback;
    sQueueLength++;
}

/*
 * The result is the number of the command, or 0 if the queue is full.
 *
 * RETRIES is for a drive that gives an error. This drive gives one only for a position that is
 * not a time. The library gives the position of PARAM to the drive with 0 retries. So after an
 * error it goes on with COMMAND, and the drive stays at its place. The game uses this:
 * Snd_ResumeXa gives a mode (0xC8) as the position, and the sound goes on after a pause.
 */
s32 Psx_DsCommand(s32 command, const u8 *param, DsCallback callback, s32 retries)
{
    (void)retries;
    command &= 0xFF;
    if (param != NULL && TakesPosition(command)) {
        if (sQueueLength == QUEUE_SIZE) {
            return 0;
        }
        sLastNumber++;
        Enqueue(COMMAND_SETLOC, param, NULL);
        QueueEntry(sQueueLength - 1)->isRefused = !IsPosition(param);
        SendNext();
        param = NULL; /* the drive has it now, or it refused it */
    }
    if (sQueueLength == QUEUE_SIZE) {
        return 0;
    }
    sLastNumber++;
    Enqueue(command, param, callback);
    SendNext();
    return sLastNumber;
}

/* Pause, set the mode, set the position, and then COMMAND. */
s32 Psx_DsPacket(s32 mode, const CdlLOC *position, s32 command, DsCallback callback, s32 retries)
{
    u8 modeByte = (u8)mode;

    (void)retries;
    command &= 0xFF;
    if (Psx_DsPosToInt(position) < 0) {
        return 0;
    }
    if (command != COMMAND_SEEK && command != COMMAND_READ_STREAM) {
        Platform_Stop("The game called DsPacket with the command 0x%02X. "
                      "The native build does not have this yet.", (unsigned int)command);
    }
    if (sQueueLength + 4 > QUEUE_SIZE) {
        return 0;
    }
    sLastNumber++;
    Enqueue(COMMAND_PAUSE, NULL, NULL);
    Enqueue(COMMAND_SETMODE, &modeByte, NULL);
    Enqueue(COMMAND_SETLOC, (const u8 *)position, NULL);
    Enqueue(command, NULL, callback);
    SendNext();
    return sLastNumber;
}

/* The volume of the CD sound: left to left, left to right, right to right, right to
   left. */
s32 Psx_DsMix(const u8 *volume)
{
    Sound_Log("DsMix(%d, %d, %d, %d)", volume[0], volume[1], volume[2], volume[3]);
    Xa_SetVolume(volume);
    return 1;
}

/* The functions that wait for the end of a command. */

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

    if (sLeft > 0 || sStreaming) {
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

void Cd_SetStreamListener(CdStreamListener listener)
{
    sStreamListener = listener;
}

void Cd_StartStream(int mode)
{
    if (!Disc_IsOpen()) {
        Platform_Stop("The game used the CD, but the program has no disc.");
    }
    if (sLeft > 0 || sStreaming) {
        Platform_Stop("The game started a stream before the end of the read before it. "
                      "The native build does not permit this.");
    }
    sMode = (u8)mode;
    sNext = Psx_CdPosToInt(&sPosition);
    sHasTarget = 0;
    sPart = 0;
    sStreaming = 1;
    Xa_Start();
}

/* Give a sector to the decoder, if it has sound and the drive does not leave it out. The result
   is 1 if the sector is a sound. */
static int TakeSound(const u8 *raw)
{
    if (!(raw[DISC_RAW_SUBMODE] & DISC_SUBMODE_AUDIO)) {
        return 0;
    }
    if ((sMode & MODE_XA_SOUND) &&
        (!(sMode & MODE_FILTER) || (raw[DISC_RAW_FILE] == sFilter[0] && raw[DISC_RAW_CHANNEL] == sFilter[1]))) {
        Xa_PlaySector(raw);
    }
    return 1;
}

static void ReadStream(void)
{
    u8 raw[DISC_RAW_SIZE];

    sPart += sMode & MODE_DOUBLE_SPEED ? 2 * SECTORS_IN_1000_SECONDS : SECTORS_IN_1000_SECONDS;
    while (sPart >= FRAMES_IN_1000_SECONDS && sStreaming) {
        Disc_ReadRawSector(sNext, raw);
        sPart -= FRAMES_IN_1000_SECONDS;
        sNext++;
        if (!TakeSound(raw) && sStreamListener != NULL) {
            sStreamListener(raw + DISC_RAW_DATA);
        }
    }
}

/* The sectors of a sound go by. The game stops the drive after the end of the sound. */
static void PlaySound(void)
{
    u8 raw[DISC_RAW_SIZE];

    sPart += sMode & MODE_DOUBLE_SPEED ? 2 * SECTORS_IN_1000_SECONDS : SECTORS_IN_1000_SECONDS;
    while (sPart >= FRAMES_IN_1000_SECONDS) {
        sPart -= FRAMES_IN_1000_SECONDS;
        if (sNext < Disc_SectorCount()) {
            Disc_ReadRawSector(sNext, raw);
            TakeSound(raw);
        }
        sNext++;
    }
}

/* One vertical blank goes by: the drive gives the sectors of that time. */
static void ReadSectors(void)
{
    if (sSound) {
        if (Clock_HasSound()) {
            PlaySound();
        }
        return;
    }
    if (sStreaming) {
        ReadStream();
        return;
    }
    if (sLeft == 0) {
        return;
    }
    sPart += sMode & MODE_DOUBLE_SPEED ? 2 * SECTORS_IN_1000_SECONDS : SECTORS_IN_1000_SECONDS;
    while (sPart >= FRAMES_IN_1000_SECONDS && sLeft > 0) {
        sPart -= FRAMES_IN_1000_SECONDS;
        Disc_ReadSector(sNext, sTarget);
        sNext++;
        sTarget += DISC_SECTOR_SIZE;
        sLeft--;
    }
    if (sLeft == 0 && sReadEnds != NULL) {
        sReadEnds(&sRead);
    }
}

/* One vertical blank goes by for the drive, and then for the queue. */
static void StepDrive(void)
{
    ReadSectors();
    StepQueue();
    Clock_HoldSpeed(sStreaming && !sSound);
}

/* Start to read at the last position. The result is 1, or 0 for no sectors. */
s32 Psx_CdRead(s32 sectors, void *buffer, s32 mode)
{
    if (!Disc_IsOpen()) {
        Platform_Stop("The game used the CD, but the program has no disc.");
    }
    WaitForQueue();
    if (sSound) {
        /* The drive goes to another place, so the sound ends. */
        sStreaming = 0;
        sSound = 0;
    }
    if (sLeft > 0 || sStreaming) {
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
    sHasTarget = 0;
    sTarget = buffer;
    sPart = 0;
    sRead.buffer = buffer;
    sRead.sector = sNext;
    sRead.count = sectors;
    if (sReadStarts != NULL) {
        sReadStarts(&sRead);
    }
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

/* The function CD_initvol: the CD is on, with the full volume. */
static void StartVolume(void)
{
    static const u8 volume[4] = { 0x80, 0, 0x80, 0 };

    if (Sound_Read(SPU_MAIN_NOW) == 0 && Sound_Read(SPU_MAIN_NOW + 2) == 0) {
        Sound_Write(SPU_MAIN_LEFT, 0x3FFF);
        Sound_Write(SPU_MAIN_RIGHT, 0x3FFF);
    }
    Sound_Write(SPU_CD_LEFT, 0x3FFF);
    Sound_Write(SPU_CD_RIGHT, 0x3FFF);
    Sound_Write(SPU_CONTROL, 0xC001);
    Xa_SetVolume(volume);
}

s32 Psx_DsInit(void)
{
    StartVolume();
    Psx_ResetCallback();
    memset(&sPosition, 0, sizeof(sPosition));
    memset(sAnswer, 0, sizeof(sAnswer));
    sMode = 0;
    sLeft = 0;
    sStreaming = 0;
    sSound = 0;
    sHasTarget = 0;
    sNext = 0;
    sQueueFirst = 0;
    sQueueLength = 0;
    sQueueNext = 0;
    sWait = WAIT_NONE;
    sLibraryMode = 0;
    Clock_SetCallback(DS_CALLBACK_SLOT, StepDrive);
    return 1;
}

/* The level selects the messages that the library prints. There are none here. */
s32 Psx_DsSetDebug(s32 level)
{
    s32 before = sDebugLevel;

    sDebugLevel = level;
    return before;
}

/* The disc is always in the drive. */
s32 Psx_DsSystemStatus(void)
{
    return sWait == WAIT_NONE && sQueueLength == 0 ? STATUS_READY : STATUS_BUSY;
}

/* Entry 0 is the end of the disc, and entry N is the start of track N. The result is
   the number of tracks. */
s32 Psx_DsGetToc(CdlLOC *toc)
{
    u8 track, answer[ANSWER_SIZE];

    if (sQueueLength > 0) {
        Psx_DsFlush();
    }
    for (track = 0; track <= 1; track++) {
        Control(COMMAND_GET_TD, &track, answer);
        toc[track].minute = answer[1];
        toc[track].second = answer[2];
        toc[track].sector = 0; /* the library does not write the last byte */
    }
    return 1;
}

/*
 * The function removes all commands from the queue. The drive has a command that it got
 * before, so that one has its effect, but its callback does not come. A command that did
 * not go to the drive is lost. The wait after a change of the speed goes on.
 */
void Psx_DsFlush(void)
{
    sQueueFirst = 0;
    sQueueLength = 0;
    sQueueNext = 0;
    if (sWait != WAIT_SPEED) {
        sWait = WAIT_NONE;
    }
}

/*
 * LIBSND with no audio device: the sound functions, and no sound.
 *
 * This is the exception to rule 4 of CLAUDE.md that the owner decided
 * (docs/native-plan.md, "Decisions"). It ends when the sound part of the
 * platform layer is done. Two kinds of function are here:
 *
 *   - Functions with a result or a state that the game can see: the VAB table,
 *     the memory of the sound chip and the sequence table. Their results, and
 *     what they write to the VAB header, are those of the PS1 library.
 *   - Functions that only change the sound. They have no effect, and each call
 *     goes to the log with the words "no effect". docs/native-plan.md, "The
 *     sound functions with no effect", is the tracked list. Change that list
 *     when a function changes here.
 *
 * No function makes sound, also not one of the first kind.
 *
 * The behavior was read from the library code of the US exe: the objects VS_VH,
 * VS_VTB, VS_VTC, VS_VAB, SSOPENQ, SEQINIT, SSCLOSE, SSTABLE, SSINIT and
 * SSSTART of LIBSND, and S_M_M, S_M_F, S_M_INT, S_M_INIT and S_IT of LIBSPU.
 * The JP library differs in three of them, but its results are the same.
 *
 * Each integer parameter is an int here, and the function cuts it to the type
 * of the library. The C files of the game do not all have the same prototypes.
 */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "frame_clock.h"
#include "platform.h"
#include "sound_log.h"

int Psx_EnterCriticalSection(void);
void Psx_ExitCriticalSection(void);
void *Psx_ResetCallback(void);

void Psx_SsInit(void);
void Psx_SsSetTableSize(void *table, int sequences, int parts);
void Psx_SsSetTickMode(int mode);
void Psx_SsStart2(void);
void Psx_SsEnd(void);
void Psx_SsQuit(void);
short Psx_SsVabOpenHead(unsigned char *head, int vab);
short Psx_SsVabTransBody(unsigned char *body, int vab);
short Psx_SsVabTransCompleted(int wait);
void Psx_SsVabClose(int vab);
short Psx_SsSeqOpen(unsigned char *data, int vab);
void Psx_SsSeqClose(int sequence);
void Psx_SsSeqPlay(int sequence, int mode, int count);
void Psx_SsSeqPause(int sequence);
void Psx_SsSeqReplay(int sequence);
void Psx_SsSeqSetVol(int sequence, int left, int right);
void Psx_SsSeqSetCrescendo(int sequence, int volume, int time);
void Psx_SsSeqSetDecrescendo(int sequence, int volume, int time);
void Psx_SsSetMVol(int left, int right);
void Psx_SsSetSerialVol(int input, int left, int right);
void Psx_SsSetMono(void);
void Psx_SsSetStereo(void);
void Psx_SsVoKeyOn(int program, int pitch, int left, int right);
void Psx_SsVoKeyOff(int program, int pitch);
void Psx_SsUtAllKeyOff(int mode);
void Psx_SsUtSetReverbType(int type);
void Psx_SsUtSetReverbDepth(int left, int right);
void Psx_SsUtReverbOn(void);

/* ---- The log ---- */

static FILE *sLog; /* null: stderr */

void Sound_SetLog(FILE *file)
{
    sLog = file;
}

/* Write one call to the log. The number is the frame of the frame clock, so two
   runs with the same input give the same log. */
static void Log(const char *format, ...) PLATFORM_FORMAT(1, 2);

static void Log(const char *format, ...)
{
    FILE *out = sLog != NULL ? sLog : stderr;
    va_list args;

    fprintf(out, "sound: frame %u: ", Clock_StepCount());
    va_start(args, format);
    vfprintf(out, format, args);
    va_end(args);
    fputc('\n', out);
}

void Sound_LogNoEffect(const char *what)
{
    Log("%s: no effect", what);
}

/* ---- The memory of the sound chip ---- */

/* The library keeps the first 0x1010 bytes: the capture buffers and one block. */
#define SPU_MEMORY_START 0x1010u
#define SPU_MEMORY_END 0x80000u
#define SPU_UNIT 8u

#define VAB_COUNT 16

enum { VAB_FREE = 0, VAB_READY = 1, VAB_HEAD_ONLY = 2 };

/* Each block of sound memory belongs to one VAB, so the table has all blocks. */
static struct {
    int state;
    unsigned int address;
    unsigned int size; /* a multiple of SPU_UNIT; 0 if the VAB has no block */
} sVabs[VAB_COUNT];

/* 1 from SsVabOpenHead to the end of the transfer of the body. The library
   opens no other VAB in that time. */
static int sInTransfer;

/* The function SpuMalloc: the first place from the start of the memory with
   SIZE free bytes. The result is 0 if there is none. */
static unsigned int FindSoundMemory(unsigned int size)
{
    unsigned int address = SPU_MEMORY_START;
    unsigned int need = size != 0 ? size : 1; /* the place is free also for no bytes */
    int i = 0;

    while (i < VAB_COUNT) {
        if (sVabs[i].size != 0 && address < sVabs[i].address + sVabs[i].size &&
            sVabs[i].address < address + need) {
            address = sVabs[i].address + sVabs[i].size;
            i = 0; /* the new place can be in a block that was checked before */
        } else {
            i++;
        }
    }
    return address + size <= SPU_MEMORY_END ? address : 0;
}

/* ---- The VAB: a bank of sounds ---- */

#define VAB_HEADER_SIZE 0x20
#define VAB_PROGRAM_SIZE 0x10
#define VAB_TONES_SIZE 0x200 /* the tones of one program */
#define VAB_BODY_COUNT 256

static unsigned int Read16(const unsigned char *place)
{
    return place[0] | (unsigned int)place[1] << 8;
}

static unsigned int Read32(const unsigned char *place)
{
    return Read16(place) | Read16(place + 2) << 16;
}

static void Write16(unsigned char *place, unsigned int value)
{
    place[0] = (unsigned char)value;
    place[1] = (unsigned char)(value >> 8);
}

static void Write32(unsigned char *place, unsigned int value)
{
    Write16(place, value);
    Write16(place + 2, value >> 16);
}

/* The slot for a new VAB, or -1. The number -1 asks for the first free slot. */
static int FindSlot(int vab)
{
    int i;

    if (vab == -1) {
        for (i = 0; i < VAB_COUNT; i++) {
            if (sVabs[i].state == VAB_FREE) {
                return i;
            }
        }
        return -1;
    }
    /* The library reads before its table for a number below -1. */
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_FREE) {
        return -1;
    }
    return vab;
}

/* Read the header at HEAD into the free slot. The result is null, or the reason
   why the library does not open it. */
static const char *OpenHead(unsigned char *head, int slot)
{
    unsigned char *programs = head + VAB_HEADER_SIZE;
    unsigned int id = Read32(head);
    int version = (int)Read32(head + 4);
    int programCount = (id & 0xFF) == 'p' && version >= 5 ? 128 : 64;
    unsigned int usedPrograms = Read16(head + 0x12);
    unsigned int lastBody = head[0x16];
    unsigned int sizes[VAB_BODY_COUNT];
    unsigned int total = 0, address, i;
    unsigned char *sizeTable;

    if (id >> 8 != 0x564142) { /* "VAB" */
        return "the header is not a VAB header";
    }
    if (usedPrograms > (unsigned int)programCount) {
        return "the header has too many programs";
    }
    /* The library writes to the header: the place of the tones of each program. */
    for (i = 0; i < (unsigned int)programCount; i++) {
        unsigned char *program = programs + i * VAB_PROGRAM_SIZE;

        Write32(program + 8, total);
        if (program[0] != 0) {
            total++;
        }
    }
    sizeTable = programs + programCount * VAB_PROGRAM_SIZE + usedPrograms * VAB_TONES_SIZE;
    total = 0;
    for (i = 0; i <= lastBody; i++) {
        sizes[i] = Read16(sizeTable + i * 2) << (version >= 5 ? 3 : 2);
        total += sizes[i];
    }
    /* SpuMalloc makes the size a multiple of 8. */
    i = (total + SPU_UNIT - 1) & ~(SPU_UNIT - 1);
    address = FindSoundMemory(i);
    if (address == 0) {
        return "the sound memory has no room";
    }
    sVabs[slot].address = address;
    sVabs[slot].size = i;
    /* It also writes the end of each body in sound memory, in units of 8 bytes. */
    total = 0;
    for (i = 0; i <= lastBody; i++) {
        total += sizes[i];
        Write16(programs + i / 2 * VAB_PROGRAM_SIZE + (i % 2 == 0 ? 0xC : 0xE), (address + total) >> 3);
    }
    return NULL;
}

short Psx_SsVabOpenHead(unsigned char *head, int vab)
{
    const char *error;
    int slot;

    vab = (short)vab;
    if (sInTransfer) {
        Log("SsVabOpenHead(0x%08X, %d) = -1: the transfer of another VAB is not complete",
            Ps1_AddressOf(head), vab);
        return -1;
    }
    slot = FindSlot(vab);
    error = slot < 0 ? "the slot is not free" : OpenHead(head, slot);
    if (error != NULL) {
        Log("SsVabOpenHead(0x%08X, %d) = -1: %s", Ps1_AddressOf(head), vab, error);
        return -1;
    }
    sInTransfer = 1;
    sVabs[slot].state = VAB_HEAD_ONLY;
    Log("SsVabOpenHead(0x%08X, %d) = %d: 0x%X bytes at 0x%05X of the sound memory", Ps1_AddressOf(head), vab,
        slot, sVabs[slot].size, sVabs[slot].address);
    return (short)slot;
}

/* The transfer has no effect: the program has no sound memory to fill. The state
   and the result are those of the library. */
short Psx_SsVabTransBody(unsigned char *body, int vab)
{
    vab = (short)vab;
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_HEAD_ONLY) {
        sInTransfer = 0;
        Log("SsVabTransBody(0x%08X, %d) = -1: SsVabOpenHead did not open this VAB", Ps1_AddressOf(body), vab);
        return -1;
    }
    sVabs[vab].state = VAB_READY;
    Log("SsVabTransBody(0x%08X, %d) = %d: no effect", Ps1_AddressOf(body), vab, vab);
    return (short)vab;
}

/* The transfer takes no time here, so it is complete at the first call. The time
   on the PS1 was not measured. */
short Psx_SsVabTransCompleted(int wait)
{
    sInTransfer = 0;
    Log("SsVabTransCompleted(%d) = 1", (short)wait);
    return 1;
}

void Psx_SsVabClose(int vab)
{
    vab = (short)vab;
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_READY) {
        Log("SsVabClose(%d): this VAB is not ready, so the library does nothing", vab);
        return;
    }
    sVabs[vab].state = VAB_FREE;
    sVabs[vab].size = 0;
    Log("SsVabClose(%d)", vab);
}

/* ---- The sequence: a piece of music ---- */

#define SEQUENCE_COUNT 32

/* One bit for each sequence that is open, or that the table does not have. */
static unsigned int sSequencesUsed;
static int sTableSize;

/* The library uses a sequence number with no check, and then it reads and writes
   at a wrong place. The game does not do that, so this stops. */
static int Sequence(const char *name, int sequence)
{
    sequence = (short)sequence;
    if (sequence < 0 || sequence >= sTableSize) {
        Platform_Stop("The game called %s with the sequence %d. The table has %d.", name, sequence, sTableSize);
    }
    return sequence;
}

/* The library keeps its state in TABLE, with PS1 addresses in it. A host pointer
   does not fit there, and no game code reads it. So TABLE does not change. */
void Psx_SsSetTableSize(void *table, int sequences, int parts)
{
    int i;

    (void)table;
    sequences = (short)sequences;
    if (sequences < 0 || sequences > SEQUENCE_COUNT) {
        Platform_Stop("The game called SsSetTableSize with %d sequences. The limit is %d.",
                      sequences, SEQUENCE_COUNT);
    }
    sTableSize = sequences;
    for (i = sequences; i < SEQUENCE_COUNT; i++) {
        sSequencesUsed |= 1u << i;
    }
    Log("SsSetTableSize(%d, %d)", sequences, (short)parts);
}

short Psx_SsSeqOpen(unsigned char *data, int vab)
{
    int sequence = 0;

    vab = (short)vab;
    while (sequence < SEQUENCE_COUNT && (sSequencesUsed >> sequence & 1)) {
        sequence++;
    }
    if (sequence == SEQUENCE_COUNT) {
        Log("SsSeqOpen(0x%08X, %d) = -1: all sequences are open", Ps1_AddressOf(data), vab);
        return -1;
    }
    Sequence("SsSeqOpen", sequence); /* it stops if the game gave no table */
    sSequencesUsed |= 1u << sequence;
    if (data[0] != 'S' && data[0] != 'p') {
        /* The library prints an error, but its result is the number. */
        Log("SsSeqOpen(0x%08X, %d) = %d: the data is not a sequence", Ps1_AddressOf(data), vab, sequence);
        return (short)sequence;
    }
    if (data[7] != 1) {
        /* The library does not free the sequence here. */
        Log("SsSeqOpen(0x%08X, %d) = -1: the version of the sequence is not 1", Ps1_AddressOf(data), vab);
        return -1;
    }
    Log("SsSeqOpen(0x%08X, %d) = %d", Ps1_AddressOf(data), vab, sequence);
    return (short)sequence;
}

void Psx_SsSeqClose(int sequence)
{
    sequence = Sequence("SsSeqClose", sequence);
    sSequencesUsed &= ~(1u << sequence);
    Log("SsSeqClose(%d)", sequence);
}

/* ---- The start and the end ---- */

/* SsInit, SsStart2, SsEnd and SsQuit have a critical section on the PS1, so the
   interrupts are on after each one. */
static void TurnInterruptsOn(void)
{
    Psx_EnterCriticalSection();
    Psx_ExitCriticalSection();
}

void Psx_SsInit(void)
{
    Psx_ResetCallback();
    TurnInterruptsOn();
    memset(sVabs, 0, sizeof(sVabs));
    sInTransfer = 0;
    sSequencesUsed = 0;
    Log("SsInit()");
}

/*
 * With tick mode 1, the PS1 library sets VBlank callback 4. It plays the
 * sequence, and the game does not see it. So there is no callback here.
 */
void Psx_SsStart2(void)
{
    TurnInterruptsOn();
    Log("SsStart2(): no effect");
}

void Psx_SsEnd(void)
{
    TurnInterruptsOn();
    Log("SsEnd(): no effect");
}

void Psx_SsQuit(void)
{
    TurnInterruptsOn();
    Log("SsQuit(): no effect");
}

/* ---- The functions with no effect ---- */

void Psx_SsSetTickMode(int mode)
{
    Log("SsSetTickMode(%d): no effect", mode);
}

void Psx_SsSeqPlay(int sequence, int mode, int count)
{
    sequence = Sequence("SsSeqPlay", sequence);
    Log("SsSeqPlay(%d, %d, %d): no effect", sequence, (signed char)mode, (short)count);
}

void Psx_SsSeqPause(int sequence)
{
    Log("SsSeqPause(%d): no effect", Sequence("SsSeqPause", sequence));
}

void Psx_SsSeqReplay(int sequence)
{
    Log("SsSeqReplay(%d): no effect", Sequence("SsSeqReplay", sequence));
}

void Psx_SsSeqSetVol(int sequence, int left, int right)
{
    sequence = Sequence("SsSeqSetVol", sequence);
    Log("SsSeqSetVol(%d, %d, %d): no effect", sequence, (short)left, (short)right);
}

void Psx_SsSeqSetCrescendo(int sequence, int volume, int time)
{
    sequence = Sequence("SsSeqSetCrescendo", sequence);
    Log("SsSeqSetCrescendo(%d, %d, %d): no effect", sequence, (short)volume, time);
}

void Psx_SsSeqSetDecrescendo(int sequence, int volume, int time)
{
    sequence = Sequence("SsSeqSetDecrescendo", sequence);
    Log("SsSeqSetDecrescendo(%d, %d, %d): no effect", sequence, (short)volume, time);
}

void Psx_SsSetMVol(int left, int right)
{
    Log("SsSetMVol(%d, %d): no effect", (short)left, (short)right);
}

void Psx_SsSetSerialVol(int input, int left, int right)
{
    Log("SsSetSerialVol(%d, %d, %d): no effect", (signed char)input, (short)left, (short)right);
}

void Psx_SsSetMono(void)
{
    Log("SsSetMono(): no effect");
}

void Psx_SsSetStereo(void)
{
    Log("SsSetStereo(): no effect");
}

/* PROGRAM has the VAB in its high byte, and PITCH has the tone or the note
   there. The library gives the number of a voice. The game does not read it, so
   the function has no result here. */
void Psx_SsVoKeyOn(int program, int pitch, int left, int right)
{
    Log("SsVoKeyOn(0x%X, 0x%X, %d, %d): no effect", (unsigned int)program, (unsigned int)pitch,
        (unsigned short)left, (unsigned short)right);
}

void Psx_SsVoKeyOff(int program, int pitch)
{
    Log("SsVoKeyOff(0x%X, 0x%X): no effect", (unsigned int)program, (unsigned int)pitch);
}

void Psx_SsUtAllKeyOff(int mode)
{
    Log("SsUtAllKeyOff(%d): no effect", (short)mode);
}

void Psx_SsUtSetReverbType(int type)
{
    Log("SsUtSetReverbType(%d): no effect", (short)type);
}

void Psx_SsUtSetReverbDepth(int left, int right)
{
    Log("SsUtSetReverbDepth(%d, %d): no effect", (short)left, (short)right);
}

void Psx_SsUtReverbOn(void)
{
    Log("SsUtReverbOn(): no effect");
}

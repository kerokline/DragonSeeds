/*
 * LIBSND: the sound effects and the music.
 *
 * The behavior was read from the library code of the US exe (LIBSND 4.3, and the parts of
 * LIBSPU that it uses) and of the JP exe (LIBSND 4.2). They differ in four parts:
 * the pitch of a note, the fades of the music, the release of a note with the damper, and the
 * reset of the reverb memory. A comment at each part tells the difference.
 *
 * The library gives the same values to the sound chip, in the same order, as the PS1 library.
 * native/tests/sound_replay.c checks that with a record from the emulator. It does not copy
 * the writes of a transfer to the sound memory: Sound_WriteRam does the transfer.
 *
 * The game uses one part for each sequence, tick mode 1, and no function for the state of
 * one voice. The code here has only that. Other uses stop the program.
 *
 * Each integer parameter is an int here, and the function cuts it to the type of the
 * library. The C files of the game do not all have the same prototypes.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "disc_version.h"
#include "frame_clock.h"
#include "platform.h"
#include "sound.h"
#include "sound_log.h"
#include "spu.h"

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
    unsigned int bodySize;
    unsigned char *head, *programs, *tones;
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

static int sProgramLimit;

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
    sProgramLimit = programCount;
    sVabs[slot].head = head;
    sVabs[slot].programs = programs;
    sVabs[slot].tones = programs + programCount * VAB_PROGRAM_SIZE;
    sizeTable = programs + programCount * VAB_PROGRAM_SIZE + usedPrograms * VAB_TONES_SIZE;
    total = 0;
    for (i = 0; i <= lastBody; i++) {
        sizes[i] = Read16(sizeTable + i * 2) << (version >= 5 ? 3 : 2);
        total += sizes[i];
    }
    sVabs[slot].bodySize = total;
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

/* ---- The voices ---- */

#define CALLBACK_SLOT CLOCK_SOUND_SLOT /* the VBlank callback of the library */
#define TICKS_IN_SECOND 60

/* The sequence number of the notes that the game plays itself: the sound effects. */
#define EFFECT 0x21
#define NOISE_BODY 0xFF /* a tone with this body plays the noise of the chip */
#define TONE_REVERB 4   /* the bit in the mode of a tone */

enum { KEY_NONE = 0, KEY_ON = 1, KEY_NOISE = 2 };

typedef struct {
    int body; /* the number of the sound in the VAB. 0: none */
    int age;  /* the count of notes after this one */
    unsigned int pitch;
    unsigned int envelope;
    int velocity, pan, channel;
    int note, sequence;
    int bank; /* the place of the tones of the program */
    int program, tone, vab, priority;
    int key;
} Voice;

/* The values for the chip. Flush writes the registers with a bit in "changed". */
enum { CHANGED_VOLUME = 3, CHANGED_PITCH = 4, CHANGED_START = 8, CHANGED_ADSR = 0x30 };

typedef struct {
    unsigned int left, right, pitch, start, adsr1, adsr2;
    unsigned int changed;
} VoiceRegisters;

static Voice sVoices[SPU_VOICE_COUNT];
static VoiceRegisters sRegisters[SPU_VOICE_COUNT];

/* One bit for each voice. */
static unsigned int sKeyOn, sKeyOff, sReverbVoices, sNoiseVoices;

/* The voices with the envelope 0, in each of the last 16 ticks. */
static unsigned int sSilent[16];
static int sSilentAt;

static unsigned int sDamper;
static int sIsMono;

/* The VAB and the program that the library used last. */
static struct {
    unsigned char *head, *programs, *tones;
    int bank;
} sNow;

/* Find the program of a VAB. The result is -1 if the VAB is not ready. Then sNow does not change. */
static int SetUp(int vab, int program)
{
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_READY || (short)program >= sProgramLimit) {
        return -1;
    }
    sNow.head = sVabs[vab].head;
    sNow.programs = sVabs[vab].programs;
    sNow.tones = sVabs[vab].tones;
    sNow.bank = (signed char)sNow.programs[(short)program * VAB_PROGRAM_SIZE + 8];
    return 0;
}

/* The bytes of a program: the count of tones, the volume, and the pan at 4. */
static unsigned char *ProgramAt(int program)
{
    return sNow.programs + program * VAB_PROGRAM_SIZE;
}

/* The bytes of a tone. */
enum {
    TONE_PRIORITY = 0, TONE_MODE = 1, TONE_VOLUME = 2, TONE_PAN = 3, TONE_CENTER = 4, TONE_SHIFT = 5,
    TONE_LOWEST = 6, TONE_HIGHEST = 7, TONE_BEND_DOWN = 0xC, TONE_BEND_UP = 0xD, TONE_ADSR1 = 0x10,
    TONE_ADSR2 = 0x12, TONE_BODY = 0x16
};
#define TONE_SIZE 0x20

static unsigned char *ToneAt(int bank, int tone)
{
    return sNow.tones + (bank * 16 + tone) * TONE_SIZE;
}

/* The key off and the key on of one voice exclude each other. The last one stays. */
static void SetKeyOn(int voice)
{
    sKeyOn |= 1u << voice;
    sKeyOff &= ~sKeyOn;
}

static void SetKeyOff(int voice)
{
    sVoices[voice].key = KEY_NONE;
    sVoices[voice].pitch = 0;
    sVoices[voice].body = 0;
    sKeyOff |= 1u << voice;
    sKeyOn &= ~sKeyOff;
}

/* The registers of a voice, in the order of SpuSetVoiceAttr. */
static void WriteVoice(int voice, const VoiceRegisters *from, unsigned int which)
{
    unsigned int base = (unsigned int)voice * 0x10;

    if (which & CHANGED_PITCH) {
        Sound_Write(base + SPU_VOICE_PITCH, from->pitch);
    }
    if (which & CHANGED_VOLUME) {
        Sound_Write(base + SPU_VOICE_LEFT, from->left & 0x7FFF);
        Sound_Write(base + SPU_VOICE_RIGHT, from->right & 0x7FFF);
    }
    if (which & CHANGED_START) {
        Sound_Write(base + SPU_VOICE_START, from->start);
    }
    if (which & CHANGED_ADSR) {
        Sound_Write(base + SPU_VOICE_ADSR1, from->adsr1);
        Sound_Write(base + SPU_VOICE_ADSR2, from->adsr2);
    }
}

/* A register pair with one bit for each voice. */
static void WriteVoiceMask(unsigned int offset, unsigned int mask)
{
    Sound_Write(offset, mask & 0xFFFF);
    Sound_Write(offset + 2, mask >> 16 & 0xFF);
}

/* The values of a voice that makes no sound. */
static void ResetVoice(int voice)
{
    static const VoiceRegisters silent = { 0, 0, 0x1000, 0x1000 / SPU_UNIT, 0x80FF, 0x4000, 0 };

    WriteVoice(voice, &silent, CHANGED_PITCH | CHANGED_VOLUME | CHANGED_START | CHANGED_ADSR);
    SetKeyOff(voice);
}

/* The start of each tick: read the envelopes, and give the new values to the chip. */
static void Flush(void)
{
    unsigned int silent = 0xFFFFFFFF;
    int i;

    sSilentAt = (sSilentAt + 1) & 15;
    sSilent[sSilentAt] = 0;
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        sVoices[i].envelope = Sound_Read((unsigned int)i * 0x10 + SPU_VOICE_ENVELOPE);
        if (sVoices[i].envelope == 0) {
            sSilent[sSilentAt] |= 1u << i;
        }
    }
    /* The library uses 15 of the 16 words. */
    for (i = 0; i < 15; i++) {
        silent &= sSilent[i];
    }
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        if (silent >> i & 1) {
            if (sVoices[i].key == KEY_NOISE) {
                unsigned int noise = Sound_Read(SPU_NOISE) | Sound_Read(SPU_NOISE + 2) << 16;

                WriteVoiceMask(SPU_NOISE, noise & ~(1u << i));
            }
            sVoices[i].key = KEY_NONE;
        }
    }
    sKeyOn &= ~sKeyOff;
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        WriteVoice(i, &sRegisters[i], sRegisters[i].changed);
        sRegisters[i].changed = 0;
    }
    WriteVoiceMask(SPU_KEY_OFF, sKeyOff);
    WriteVoiceMask(SPU_KEY_ON, sKeyOn);
    WriteVoiceMask(SPU_REVERB_VOICES, sReverbVoices);
    WriteVoiceMask(SPU_NOISE, sNoiseVoices);
    sKeyOff = 0;
    sKeyOn = 0;
    sNoiseVoices = 0;
}

/* ---- The pitch ---- */

/* LIBSND 4.2 has 16 steps in a semitone, and one table: 0x1000 * 2^(i/192). */
#define FINE_STEPS_42 16
static unsigned int sPitches[12 * FINE_STEPS_42];

static void MakePitches42(void)
{
    int i;

    for (i = 0; i < 12 * FINE_STEPS_42; i++) {
        sPitches[i] = (unsigned int)(0x1000 * pow(2.0, i / (12.0 * FINE_STEPS_42)));
    }
}

/* KEY is the distance in semitones from five octaves below the normal pitch. */
static unsigned int PitchOf(int key, int fine)
{
    int octave = key / 12;
    int index = (key - octave * 12) * FINE_STEPS_42 + fine;

    if (index < 0) {
        Platform_Stop("A note is too low: %d semitones.", key - 60);
    }
    octave -= 5;
    return (octave > 0 ? sPitches[index] << octave : sPitches[index] >> -octave) & 0xFFFF;
}

static unsigned int NotePitch42(int note, const unsigned char *tone)
{
    int shift = (signed char)tone[TONE_SHIFT];
    unsigned int fine = (unsigned int)(shift / 8) & 0xFFFF;

    return PitchOf((signed char)note - ((signed char)tone[TONE_CENTER] - 60),
                   fine < FINE_STEPS_42 ? (int)fine : FINE_STEPS_42 - 1);
}

static unsigned int BendPitch42(int note, int fine, const unsigned char *tone)
{
    fine = (fine + tone[TONE_SHIFT]) / 8;
    if (fine >= FINE_STEPS_42) {
        note++;
        fine -= FINE_STEPS_42;
    }
    return PitchOf(note + 60 - tone[TONE_CENTER], fine);
}

/* LIBSND 4.3 has 128 steps in a semitone, and two tables: 0x8000 * 2^(i/12) and
   0x8000 * 2^(i/1536). It rounds the result. */
#define FINE_STEPS_43 128
static unsigned int sSemitones[12], sFine[FINE_STEPS_43];

static void MakePitches43(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        sSemitones[i] = (unsigned int)(0x8000 * pow(2.0, i / 12.0));
    }
    for (i = 0; i < FINE_STEPS_43; i++) {
        sFine[i] = (unsigned int)(0x8000 * pow(2.0, i / (12.0 * FINE_STEPS_43)));
    }
}

static unsigned int BendPitch43(int note, int fine, const unsigned char *tone)
{
    int key, octave, shift;

    fine += tone[TONE_SHIFT]; /* 0 or more, because a bend gives 0 or more */
    key = note + fine / FINE_STEPS_43 - tone[TONE_CENTER];
    octave = key / 12;
    key -= octave * 12;
    if (key < 0) {
        key += 12;
        octave--;
    }
    shift = 2 - octave;
    if (shift <= 0) {
        return 0x3FFF;
    }
    if (shift > 31) {
        Platform_Stop("A note is too low: the octave %d.", octave);
    }
    return (((sSemitones[key] * sFine[fine % FINE_STEPS_43]) >> 16) + (1u << (shift - 1))) >> shift;
}

static unsigned int NotePitch43(int note, const unsigned char *tone)
{
    return BendPitch43((signed char)note, 0, tone);
}

static void MakePitches(void)
{
    MakePitches42();
    MakePitches43();
}

static unsigned int BendPitch(int note, int fine, const unsigned char *tone)
{
    return Version_IsJp() ? BendPitch42(note, fine, tone) : BendPitch43(note, fine, tone);
}

static unsigned int NotePitch(int note, const unsigned char *tone)
{
    return Version_IsJp() ? NotePitch42(note, tone) : NotePitch43(note, tone);
}

/* ---- The volume ---- */

typedef struct {
    unsigned int left, right;
} Sides;

/* The volume of a tone before the sequence and the pans, 0 to 0x3FFF. */
static unsigned int ToneVolume(int velocity, int programVolume, int toneVolume)
{
    int volume = velocity * (sNow.head[0x18] * 0x3FFF) / (127 * 127);

    return (unsigned int)(volume * programVolume * toneVolume) / (127 * 127);
}

static void Pan(Sides *sides, int pan)
{
    if ((unsigned int)pan < 64) {
        sides->right = sides->right * (unsigned int)pan / 63;
    } else {
        sides->left = sides->left * (unsigned int)(127 - pan) / 63;
    }
}

static void SetVolume(int voice, Sides sides, int isEffect)
{
    if (sIsMono) {
        sides.left = sides.right = sides.left > sides.right ? sides.left : sides.right;
    }
    /* The volume of the music is the square. An effect keeps its volume. */
    if (!isEffect) {
        sides.left = sides.left * sides.left / 0x3FFF;
        sides.right = sides.right * sides.right / 0x3FFF;
    }
    sRegisters[voice].left = sides.left;
    sRegisters[voice].right = sides.right;
    sRegisters[voice].changed |= CHANGED_VOLUME;
}

/* ---- The sequences: the data ---- */

#define SEQUENCE_COUNT 32
#define CHANNEL_COUNT 16

enum {
    PLAYS = 1, PAUSES = 2, STOPS = 4, REPLAYS = 8, RISES = 0x10, FALLS = 0x20, HAS_ENDED = 0x200
};

typedef struct {
    const unsigned char *data; /* the next event. Null: the data was not a sequence */
    const unsigned char *start, *loop;
    unsigned int flags;
    int vab;
    int status, channel;
    int programs[CHANNEL_COUNT], pans[CHANNEL_COUNT], volumes[CHANNEL_COUNT];
    unsigned int mute; /* one bit for each channel. No function here sets it */
    int left, right;   /* the volume of the sequence */
    /* The loops of the full sequence. */
    int loops, passes;
    /* The loop in the data: controller 99 with 20 and 30. */
    int loopWaits, loopIsOn, loopCount;
    int selector; /* the last value of controller 99 */
    int registeredCount, otherCount;
    /* The time, in tenths of a tick of the data. */
    int resolution;
    unsigned int tempo, firstTempo;
    int countdown, step, firstStep;
    int wait, firstWait;
    /* The fade. */
    int fadeVolume, fadeTime, fadeAt, fadeDone;
    int fadeRate; /* only LIBSND 4.2 */
} Sequence;

static Sequence sSequences[SEQUENCE_COUNT];

/* ---- The notes ---- */

/* The priority of the new note decides. The voice with no sound is first, then the lowest
   priority, the lowest envelope, and the oldest note. The result is -1 if all voices have
   a higher priority. */
static int FindVoice(int priority)
{
    unsigned int envelope = 0xFFFF;
    int lowest = priority & 0xFFFF;
    int age = 0, best = -1, i;

    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        const Voice *voice = &sVoices[i];

        if (voice->key == KEY_NONE && voice->envelope == 0) {
            best = i;
            break;
        }
        if (voice->priority < lowest || (voice->priority == lowest && voice->envelope < envelope) ||
            (voice->priority == lowest && voice->envelope == envelope && voice->age > age)) {
            lowest = voice->priority & 0xFFFF;
            envelope = voice->envelope;
            age = voice->age;
            best = i;
        }
    }
    if (best < 0) {
        /* The library then uses voice 0 if a voice had the same priority. */
        for (i = 0; i < SPU_VOICE_COUNT; i++) {
            if (sVoices[i].priority == lowest) {
                Platform_Stop("The library found no voice for a note. This state was not expected.");
            }
        }
        return -1;
    }
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        sVoices[i].age = (short)(sVoices[i].age + 1);
    }
    sVoices[best].age = 0;
    sVoices[best].priority = priority;
    return best;
}

/* Give the sound of a tone to a voice: its start in the sound memory, and its envelope. */
static void SetSound(int number, const unsigned char *tone)
{
    VoiceRegisters *registers = &sRegisters[number];
    int body = sVoices[number].body;
    unsigned int adsr2 = Read16(&tone[TONE_ADSR2]);
    int i;

    sVoices[number].envelope = 0x7FFF;
    for (i = 0; i < 16; i++) {
        sSilent[i] &= ~(1u << number);
    }
    /* The end of the body before this one. SsVabOpenHead wrote it in the programs. */
    if (body & 1) {
        registers->start = Read16(ProgramAt((body - 1) / 2) + 0xC);
    } else {
        /* The library divides toward 0, so body 0 is program 0 too. */
        registers->start = Read16(ProgramAt((body - 1) / 2) + 0xE);
    }
    registers->adsr1 = Read16(&tone[TONE_ADSR1]);
    if (Version_IsJp()) {
        registers->adsr2 = (adsr2 + sDamper) & 0xFFFF;
    } else {
        /* LIBSND 4.3 keeps the release in its five bits. */
        registers->adsr2 = (adsr2 & 0x1F) + sDamper;
        if (registers->adsr2 > 0x1F) {
            registers->adsr2 = 0x1F;
        }
        registers->adsr2 |= adsr2 & 0xFFE0;
    }
    registers->changed |= CHANGED_START | CHANGED_ADSR;
}

static void StartNoise(int number, const unsigned char *tone)
{
    unsigned int clock = (unsigned int)((signed char)sVoices[number].note - (signed char)tone[TONE_CENTER]) & 0x3F;
    int i;

    Sound_Write(SPU_CONTROL, (Sound_Read(SPU_CONTROL) & 0xC0FF) | clock << 8);
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        sVoices[i].key &= 1; /* only one voice has the noise */
    }
    sVoices[number].pitch = 10;
    sVoices[number].key = KEY_NOISE;
    sNoiseVoices = 1u << number;
}

/* PROGRAM and TONE are numbers in the VAB of sNow. VELOCITY has the volume of the channel. */
static void StartVoice(int number, const Sequence *sequence, int velocity, const unsigned char *program,
                       const unsigned char *tone)
{
    Voice *voice = &sVoices[number];
    int isEffect = sequence == NULL;
    Sides sides;

    SetSound(number, tone);
    sides.left = sides.right = ToneVolume(velocity, (signed char)program[1], (signed char)tone[TONE_VOLUME]);
    if (!isEffect) {
        sides.left = sides.left * (unsigned int)sequence->left / 127;
        sides.right = sides.right * (unsigned int)sequence->right / 127;
    }
    Pan(&sides, tone[TONE_PAN]);
    Pan(&sides, program[4]);
    Pan(&sides, voice->pan);
    SetVolume(number, sides, isEffect);
    if (voice->body == NOISE_BODY) {
        StartNoise(number, tone);
    } else {
        voice->pitch = NotePitch(voice->note, tone);
        sRegisters[number].pitch = voice->pitch;
        sRegisters[number].changed |= CHANGED_PITCH;
        sNoiseVoices &= ~(1u << number);
    }
    SetKeyOn(number);
    if (tone[TONE_MODE] & TONE_REVERB) {
        sReverbVoices |= 1u << number;
    } else {
        sReverbVoices &= ~(1u << number);
    }
}

static void KeyOff(int sequence, int vab, int program, int note)
{
    int i;

    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        Voice *voice = &sVoices[i];

        if (voice->note != note || voice->program != program || voice->sequence != sequence || voice->vab != vab) {
            continue;
        }
        if (voice->body == NOISE_BODY) {
            /* The chip gets no key off here. The noise ends when the bit of the voice goes. */
            voice->key = KEY_NONE;
            voice->body = 0;
            voice->pitch = 0;
        } else {
            SetKeyOff(i);
        }
    }
}

/* Start a note: one voice for each tone of the program that has the note. NUMBER is the
   sequence, or EFFECT. */
static void KeyOn(int number, int vab, int programNumber, int note, int velocity, int pan)
{
    const Sequence *sequence = number == EFFECT ? NULL : &sSequences[number];
    unsigned char *program, *tones[16];
    int bodies[16];
    int count = 0, volume = velocity, bank, i;

    if (SetUp(vab, programNumber) != 0) {
        return;
    }
    if (sequence != NULL) {
        volume = velocity * sequence->volumes[sequence->channel] / 127;
    }
    volume = (signed char)volume;
    program = ProgramAt(programNumber);
    bank = sNow.bank;
    if (bank >= (int)Read16(&sNow.head[0x12])) {
        return;
    }
    if (velocity == 0) {
        KeyOff(number, vab, programNumber, note);
        return;
    }
    if ((signed char)program[0] > 16) {
        Platform_Stop("The program %d of a sound bank has %d tones. The limit is 16.", programNumber, program[0]);
    }
    for (i = 0; i < (signed char)program[0]; i++) {
        unsigned char *tone = ToneAt(bank, i);

        if (tone[TONE_LOWEST] <= (signed char)note && (signed char)note <= tone[TONE_HIGHEST]) {
            tones[count] = tone;
            bodies[count] = i;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        int free = FindVoice((signed char)tones[i][TONE_PRIORITY]);
        Voice *voice;

        if (free < 0) {
            continue;
        }
        voice = &sVoices[free];
        voice->key = KEY_ON;
        voice->sequence = number;
        voice->vab = vab;
        voice->bank = bank;
        voice->program = programNumber;
        if (sequence != NULL) {
            voice->velocity = velocity;
            voice->channel = sequence->channel;
        }
        voice->pan = pan & 0xFF;
        voice->tone = bodies[i];
        voice->note = note;
        voice->body = tones[i][TONE_BODY];
        StartVoice(free, sequence, volume, program, tones[i]);
    }
}

/* ---- The volume and the pitch of the notes that play ---- */

/* The new volume of one voice of a sequence. sNow must have its VAB. */
static void ChangeVolume(int number, const Sequence *sequence, int channelVolume, int pan)
{
    Voice *voice = &sVoices[number];
    const unsigned char *program = ProgramAt(voice->program);
    const unsigned char *tone = ToneAt(voice->bank, voice->tone);
    Sides sides;

    sides.left = sides.right = ToneVolume(voice->velocity * channelVolume / 127, program[1], tone[TONE_VOLUME]);
    sides.left = sides.left * (unsigned int)sequence->left / 127;
    sides.right = sides.right * (unsigned int)sequence->right / 127;
    Pan(&sides, tone[TONE_PAN]);
    Pan(&sides, program[4]);
    Pan(&sides, pan);
    SetVolume(number, sides, 0);
}

static void SetSequenceVolume(int number, int left, int right)
{
    Sequence *sequence = &sSequences[number];
    int i;

    left &= 0xFFFF;
    right &= 0xFFFF;
    sequence->left = left < 127 ? left : 127;
    sequence->right = right < 127 ? right : 127;
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        Voice *voice = &sVoices[i];

        if (voice->sequence == number && voice->vab == sequence->vab) {
            /* The library gives the place of the tones here, not the program. The
               difference has no effect. */
            SetUp(voice->vab, voice->bank);
            ChangeVolume(i, sequence, sequence->volumes[voice->channel], voice->pan);
        }
    }
}

/* The volume and the pan of a channel, for its notes with the program of the channel now. */
static void SetChannelVolume(int number, int volume, int pan)
{
    Sequence *sequence = &sSequences[number];
    int program = sequence->programs[sequence->channel];
    int *channelVolume = &sequence->volumes[sequence->channel];
    int i;

    SetUp(sequence->vab, program);
    pan = pan != 0 ? pan : 1;
    volume = volume != 0 ? volume : 1;
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        Voice *voice = &sVoices[i];

        if (voice->sequence == number && voice->program == program && voice->vab == sequence->vab) {
            if (*channelVolume == 0) {
                *channelVolume = 1;
            }
            ChangeVolume(i, sequence, volume, pan);
        }
    }
}

/* BEND is 0 to 127, and 64 is the normal pitch. */
static void Bend(int number, int bend)
{
    Sequence *sequence = &sSequences[number];
    int program = sequence->programs[sequence->channel];
    int i;

    SetUp(sequence->vab, program);
    bend -= 64;
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        Voice *voice = &sVoices[i];
        const unsigned char *tone;
        int note, fine = 0, amount;

        if (voice->sequence != number || voice->vab != sequence->vab || voice->program != program) {
            continue;
        }
        tone = ToneAt(sNow.bank, voice->tone);
        note = voice->note;
        if (bend > 0) {
            amount = bend * tone[TONE_BEND_UP];
            note += amount / 63;
            fine = amount % 63 * 2;
        } else if (bend < 0) {
            amount = bend * tone[TONE_BEND_DOWN];
            note += amount / 64 - 1;
            fine = amount % 64 * 2 + 127;
        }
        sRegisters[i].pitch = BendPitch(note, fine, tone);
        sRegisters[i].changed |= CHANGED_PITCH;
    }
}

static void SequenceKeyOff(int number)
{
    int i;

    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        if (sVoices[i].sequence == number) {
            SetKeyOff(i);
        }
    }
}

/* ---- The reverb ---- */

/* The reverbs of the library, in its order. The values are from psx-spx, "SPU Reverb
   Examples". SIZE is the memory that the reverb needs, at the end of the sound memory. */
#define REVERB_COUNT 10

static const struct {
    unsigned int size;
    unsigned short registers[32];
} sReverbs[REVERB_COUNT] = {
    { /* Off */
        0x10,
        { 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
          0x0000, 0x0000, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
          0x0000, 0x0000, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
          0x0000, 0x0000, 0x0001, 0x0001, 0x0001, 0x0001, 0x0000, 0x0000 } },
    { /* Room */
        0x26C0,
        { 0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80,
          0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227, 0x0374, 0x01EF,
          0x0334, 0x01B5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
          0x0000, 0x0000, 0x01B4, 0x0136, 0x00B8, 0x005C, 0x8000, 0x8000 } },
    { /* Studio Small */
        0x1F40,
        { 0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00,
          0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF, 0x0372, 0x0266,
          0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7,
          0x018F, 0x00B5, 0x00B4, 0x0080, 0x004C, 0x0026, 0x8000, 0x8000 } },
    { /* Studio Medium */
        0x4840,
        { 0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0,
          0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F, 0x07A2, 0x0616,
          0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7,
          0x042F, 0x0265, 0x0264, 0x01B2, 0x0100, 0x0080, 0x8000, 0x8000 } },
    { /* Studio Large */
        0x6FE0,
        { 0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680,
          0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C, 0x0BD9, 0x0973,
          0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2,
          0x05EA, 0x031D, 0x031C, 0x0238, 0x0154, 0x00AA, 0x8000, 0x8000 } },
    { /* Hall */
        0xADE0,
        { 0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000,
          0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD, 0x11BC, 0x0DC1,
          0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD,
          0x09C2, 0x05C1, 0x05C0, 0x041A, 0x0274, 0x013A, 0x8000, 0x8000 } },
    { /* Space Echo */
        0xF6C0,
        { 0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000,
          0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B, 0x1BC2, 0x16B2,
          0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D,
          0x1056, 0x0AE1, 0x0AE0, 0x07A2, 0x0464, 0x0232, 0x8000, 0x8000 } },
    { /* Chaos Echo */
        0x18040,
        { 0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100,
          0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
          0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
          0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000 } },
    { /* Delay */
        0x18040,
        { 0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000,
          0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
          0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
          0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000 } },
    { /* Half Echo */
        0x3C00,
        { 0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500,
          0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF, 0x02B0, 0x01D7,
          0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059,
          0x01A0, 0x00E3, 0x0058, 0x0040, 0x0028, 0x0014, 0x8000, 0x8000 } },
};

static int sReverbType;

static unsigned int ReverbStart(int type)
{
    return SPU_RAM_SIZE - sReverbs[type].size;
}

/* 1 if a VAB uses a part of the memory for the reverb. */
static int IsReverbMemoryUsed(int type)
{
    int i;

    for (i = 0; i < VAB_COUNT; i++) {
        if (sVabs[i].size != 0 && sVabs[i].address + sVabs[i].size > ReverbStart(type)) {
            return 1;
        }
    }
    return 0;
}

static void ClearReverbMemory(int type)
{
    static const unsigned char zeros[0x400];
    unsigned int address;

    if (IsReverbMemoryUsed(type)) {
        return;
    }
    for (address = ReverbStart(type); address < SPU_RAM_SIZE;) {
        unsigned int size = SPU_RAM_SIZE - address < sizeof(zeros) ? SPU_RAM_SIZE - address : sizeof(zeros);

        Sound_WriteRam(address, zeros, size);
        address += size;
    }
}

static void TurnReverb(int isOn)
{
    unsigned int control = Sound_Read(SPU_CONTROL);

    /* The library turns the reverb off if a VAB uses its memory. */
    isOn = isOn && !IsReverbMemoryUsed(sReverbType);
    Sound_Write(SPU_CONTROL, isOn ? control | 0x80 : control & 0xFF7F);
}

void Psx_SsUtSetReverbType(int type)
{
    unsigned int control;
    int number, clears, i;

    type = (short)type;
    clears = type < 0; /* a number below 0 also clears the memory */
    number = clears ? -type : type;
    Sound_Log("SsUtSetReverbType(%d)", type);
    if (number >= REVERB_COUNT) {
        return;
    }
    if (number == 0) {
        TurnReverb(0);
    }
    if (IsReverbMemoryUsed(number)) {
        return;
    }
    sReverbType = number;
    control = Sound_Read(SPU_CONTROL);
    if (control & 0x80) {
        Sound_Write(SPU_CONTROL, control & 0xFF7F);
    }
    Sound_Write(SPU_REVERB_LEFT, 0);
    Sound_Write(SPU_REVERB_RIGHT, 0);
    for (i = 0; i < 32; i++) {
        Sound_Write(SPU_REVERB_REGISTERS + (unsigned int)i * 2, sReverbs[number].registers[i]);
    }
    if (clears) {
        ClearReverbMemory(number);
    }
    Sound_Write(SPU_REVERB_START, ReverbStart(number) / SPU_UNIT);
    if (control & 0x80) {
        Sound_Write(SPU_CONTROL, Sound_Read(SPU_CONTROL) | 0x80);
    }
}

static void SetReverbDepth(int left, int right)
{
    Sound_Write(SPU_REVERB_LEFT, (unsigned int)(left * 0x7FFF / 127));
    Sound_Write(SPU_REVERB_RIGHT, (unsigned int)(right * 0x7FFF / 127));
}

void Psx_SsUtSetReverbDepth(int left, int right)
{
    Sound_Log("SsUtSetReverbDepth(%d, %d)", (short)left, (short)right);
    SetReverbDepth((short)left, (short)right);
}

void Psx_SsUtReverbOn(void)
{
    Sound_Log("SsUtReverbOn()");
    TurnReverb(1);
}

/* ---- The events of a sequence ---- */

/* The time to the next event: 7 bits in each byte. The library uses tenths. */
static void ReadWait(Sequence *sequence)
{
    unsigned int value = 0, byte;

    do {
        byte = *sequence->data++;
        value = value << 7 | (byte & 0x7F);
    } while (byte & 0x80);
    sequence->wait = (int)(value * 10);
}

/* The time of one tick of the library, from the tempo (quarter notes in a minute). If a
   tenth of a tick of the data is longer than that, the library counts ticks. */
static void SetStep(Sequence *sequence, unsigned int tempo)
{
    unsigned int speed = (unsigned int)sequence->resolution * tempo;
    unsigned int minute = TICKS_IN_SECOND * 60;

    sequence->tempo = tempo;
    if (speed == 0) {
        Platform_Stop("The speed of a sequence is 0.");
    }
    if (speed * 10 < minute) {
        /* Here a step is the count of library ticks for a tenth of a tick of the data. */
        sequence->step = sequence->countdown = (short)(TICKS_IN_SECOND * 600 / speed);
    } else {
        sequence->countdown = -1;
        sequence->step = (short)((speed * 10 + minute / 2 - 1) / minute);
    }
}

/* A tempo event, and each other event that is not a note or a controller. */
static void ReadTempo(Sequence *sequence)
{
    unsigned int length = (unsigned int)sequence->data[0] << 16 | (unsigned int)sequence->data[1] << 8 |
                          sequence->data[2];

    if (length == 0) {
        Platform_Stop("A sequence has a wrong tempo.");
    }
    sequence->data += 3;
    SetStep(sequence, 60000000 / length);
    ReadWait(sequence);
}

/* The end of the data. The library starts it again, or stops it. */
static void EndPass(int number)
{
    Sequence *sequence = &sSequences[number];

    sequence->passes = (sequence->passes + 1) & 0xFF;
    if (sequence->loops == 0 || (signed char)sequence->passes < sequence->loops) {
        if (sequence->loops != 0) {
            sequence->loop = sequence->start;
        }
        sequence->loopWaits = 0;
        sequence->wait = 0;
        sequence->data = sequence->start;
        return;
    }
    sequence->flags = (sequence->flags & ~(unsigned int)(PLAYS | REPLAYS | PAUSES)) | HAS_ENDED | STOPS;
    sequence->loop = sequence->start;
    SequenceKeyOff(number);
    sequence->wait = sequence->step;
}

/* Controller 99: 20 is the start of a loop in the data, and 30 is its end. */
static void ReadLoop(Sequence *sequence, int value)
{
    sequence->selector = value;
    if (value == 20) {
        sequence->loopWaits = 1;
        ReadWait(sequence);
        sequence->loop = sequence->data;
    } else if (value == 30) {
        int left = sequence->loopCount;

        if (left == 0) {
            sequence->loopIsOn = 0;
            ReadWait(sequence);
        } else if (left < 127) {
            sequence->loopCount--;
            ReadWait(sequence);
            if (sequence->loopCount != 0) {
                sequence->data = sequence->loop;
            } else {
                sequence->loopIsOn = 0;
            }
        } else { /* a loop with no end */
            sequence->wait = 0;
            sequence->data = sequence->loop;
        }
    } else {
        sequence->otherCount++;
        ReadWait(sequence);
    }
}

/* Controller 6: the count of a loop, or a value for the tones of a program. */
static void ReadDataEntry(Sequence *sequence, int value)
{
    if (sequence->loopWaits == 1 && sequence->loopIsOn == 0) {
        sequence->loopCount = value;
        sequence->loopWaits = 0;
        sequence->loopIsOn = 1;
    } else if (sequence->registeredCount == 2 || sequence->otherCount == 2) {
        Platform_Stop("A sequence changes a sound bank with controller 6. This is not ready.");
    }
    ReadWait(sequence);
}

static void ResetController(Sequence *sequence)
{
    int channel = sequence->channel;

    TurnReverb(0);
    sDamper = 0;
    sequence->programs[channel] = channel;
    sequence->volumes[channel] = 127;
    sequence->pans[channel] = 64;
}

static void ReadController(int number, int controller)
{
    Sequence *sequence = &sSequences[number];
    int channel = sequence->channel;
    int value = *sequence->data++;

    switch (controller) {
    case 0: sequence->vab = (signed char)value; break;
    case 6: ReadDataEntry(sequence, value); return;
    case 7:
        SetChannelVolume(number, value, sequence->pans[channel]);
        sequence->volumes[channel] = value;
        break;
    case 10:
        SetChannelVolume(number, sequence->volumes[channel], value);
        sequence->pans[channel] = value;
        break;
    case 11: /* it writes to the sound bank, as the library does */
        if (SetUp(sequence->vab, sequence->programs[channel]) == 0) {
            ProgramAt(sequence->programs[channel])[1] = (unsigned char)value;
        }
        SetChannelVolume(number, sequence->volumes[channel], sequence->pans[channel]);
        break;
    case 64: sDamper = value < 64 ? 0 : 2; break;
    case 91: SetReverbDepth(value, value); break;
    case 98:
        if (sequence->selector == 40) {
            Platform_Stop("A sequence calls a function of the game with controller 98. This is not ready.");
        }
        if (sequence->selector != 30 && sequence->selector != 20) {
            sequence->loopWaits = 0;
            sequence->otherCount++;
        }
        break;
    case 99: ReadLoop(sequence, value); return;
    case 100:
    case 101: sequence->registeredCount++; break;
    case 121: ResetController(sequence); break;
    default: break;
    }
    ReadWait(sequence);
}

/* One event. The program of the music can leave out the first byte if it is that of the
   event before. */
static void ReadEvent(int number)
{
    Sequence *sequence = &sSequences[number];
    int byte = *sequence->data++;
    int kind, note, velocity;

    if (byte & 0x80) {
        sequence->channel = byte & 0xF;
        kind = byte & 0xF0;
        if (kind != 0x90 && kind != 0xB0 && kind != 0xC0 && kind != 0xE0 && kind != 0xF0) {
            return; /* the library reads no more here, and the time does not change */
        }
        sequence->status = kind;
        byte = *sequence->data++;
    }
    switch (sequence->status) {
    case 0x90:
        note = byte;
        velocity = *sequence->data++;
        ReadWait(sequence);
        if (velocity == 0) {
            KeyOff(number, sequence->vab, sequence->programs[sequence->channel], note);
        } else if (!(sequence->mute >> sequence->channel & 1)) {
            KeyOn(number, sequence->vab, sequence->programs[sequence->channel], note, velocity,
                  sequence->pans[sequence->channel]);
        }
        break;
    case 0xB0: ReadController(number, byte); break;
    case 0xC0:
        sequence->programs[sequence->channel] = byte;
        ReadWait(sequence);
        break;
    case 0xE0: /* two bytes: the library skips the first one, the low bits of the bend */
        Bend(number, *sequence->data++);
        ReadWait(sequence);
        break;
    case 0xF0:
        if (byte == 0x2F) {
            EndPass(number);
        } else {
            ReadTempo(sequence);
        }
        break;
    default: break;
    }
}

/* The music of one tick. */
static void PlaySequence(int number)
{
    Sequence *sequence = &sSequences[number];
    int time = sequence->wait;

    if (time > sequence->step) {
        if (sequence->countdown > 0) {
            sequence->countdown--;
        } else if (sequence->countdown == 0) {
            sequence->countdown = sequence->step;
            sequence->wait--;
        } else {
            sequence->wait -= sequence->step;
        }
        return;
    }
    do {
        do {
            ReadEvent(number);
        } while (sequence->wait == 0);
        time += sequence->wait;
    } while (time < sequence->step);
    sequence->wait = time - sequence->step;
}

/* ---- The fades ---- */

/* LIBSND 4.2 changes the volume in steps: one step each "rate" ticks, or "-rate" steps
   each tick. */
static void StartFade42(Sequence *sequence, int volume, int time)
{
    if ((sequence->flags & STOPS) || volume == 0) {
        return;
    }
    if (time <= 0) {
        Platform_Stop("The game started a fade with the time %d.", time);
    }
    sequence->fadeVolume = volume;
    sequence->fadeDone = volume;
    sequence->fadeTime = time;
    sequence->fadeAt = time;
    sequence->fadeRate = time >= abs(volume) ? time / abs(volume) : -(abs(volume) / time);
}

/* FLAG is RISES or FALLS. */
static void Fade42(int number, unsigned int flag)
{
    Sequence *sequence = &sSequences[number];
    int direction = flag == RISES ? 1 : -1;
    int limit = flag == RISES ? 127 : 0;
    int left = sequence->left, right = sequence->right;
    int rate = sequence->fadeRate;

    if (--sequence->fadeAt < 0) {
        sequence->flags &= ~flag;
        return;
    }
    if (rate == 0 || (rate > 0 && sequence->fadeAt % rate != 0)) {
        return;
    }
    sequence->fadeDone = (short)(sequence->fadeDone + (rate > 0 ? -1 : rate));
    if (sequence->fadeDone < 0) {
        SetSequenceVolume(number, limit, limit);
        sequence->flags &= ~flag;
    } else if (rate > 0) {
        if (flag == RISES) {
            if (sequence->fadeDone >= 1) {
                SetSequenceVolume(number, left + 1, right + 1);
            }
        } else if (sequence->fadeDone <= 1) {
            if (left == 0 || right == 0) {
                sequence->flags &= ~flag;
            } else {
                SetSequenceVolume(number, left - 1, right - 1);
            }
        }
    } else {
        int nextLeft = left - direction * rate, nextRight = right - direction * rate;

        if (flag == RISES ? nextLeft >= 127 && nextRight >= 127 : nextLeft <= 0 && nextRight <= 0) {
            SetSequenceVolume(number, limit, limit);
            sequence->flags &= ~flag;
        }
        if ((sequence->fadeTime - sequence->fadeAt) * -rate < sequence->fadeVolume) {
            if (flag == FALLS && (left == 0 || right == 0)) {
                sequence->flags &= ~flag;
            } else {
                SetSequenceVolume(number, nextLeft, nextRight);
            }
        }
    }
    if (sequence->fadeAt == 0 || sequence->fadeDone <= 0) {
        sequence->flags &= ~flag;
    }
}

/* The library makes the volume smaller if the fade goes past the limit. */
static int RiseVolume42(const Sequence *sequence, int volume)
{
    if (sequence->left + volume >= 128) {
        return 128 - sequence->left;
    }
    return sequence->right + volume >= 128 ? 128 - sequence->right : volume;
}

static int FallVolume42(const Sequence *sequence, int volume)
{
    if (sequence->left < volume) {
        return sequence->left;
    }
    return sequence->right < volume ? sequence->right : volume;
}

/* LIBSND 4.3 finds the volume from the time. */
static void StartFade43(Sequence *sequence, int volume, int time)
{
    if ((sequence->flags & STOPS) || volume == 0) {
        return;
    }
    sequence->fadeVolume = volume;
    sequence->fadeTime = time;
    sequence->fadeAt = 0;
    sequence->fadeDone = 0;
}

static int LimitVolume(int volume)
{
    return volume < 0 ? 0 : volume > 127 ? 127 : volume;
}

/* The library has one function for the two directions. It clears only the flag of a rise,
   so the flag of a fall stays until the sequence stops. */
static void Fade43(int number, unsigned int flag)
{
    Sequence *sequence = &sSequences[number];
    int change;

    (void)flag;
    sequence->fadeAt++;
    if (sequence->fadeTime < sequence->fadeAt) {
        sequence->flags &= ~(unsigned int)RISES;
        return;
    }
    change = sequence->fadeVolume * sequence->fadeAt / sequence->fadeTime - sequence->fadeDone;
    if (change != 0) {
        int left = LimitVolume(sequence->left + change);
        int right = LimitVolume(sequence->right + change);

        sequence->fadeDone = (short)(sequence->fadeDone + change);
        SetSequenceVolume(number, left, right);
        if (left == right && (left == 127 || left == 0)) {
            sequence->flags &= ~(unsigned int)RISES;
        }
    }
}

static int RiseVolume43(const Sequence *sequence, int volume)
{
    (void)sequence;
    return volume;
}

static int FallVolume43(const Sequence *sequence, int volume)
{
    (void)sequence;
    return (short)-volume;
}

static void StartFade(Sequence *sequence, int volume, int time)
{
    if (Version_IsJp()) {
        StartFade42(sequence, volume, time);
    } else {
        StartFade43(sequence, volume, time);
    }
}

static void Fade(int number, unsigned int flag)
{
    if (Version_IsJp()) {
        Fade42(number, flag);
    } else {
        Fade43(number, flag);
    }
}

static int RiseVolume(const Sequence *sequence, int volume)
{
    return Version_IsJp() ? RiseVolume42(sequence, volume) : RiseVolume43(sequence, volume);
}

static int FallVolume(const Sequence *sequence, int volume)
{
    return Version_IsJp() ? FallVolume42(sequence, volume) : FallVolume43(sequence, volume);
}

/* ---- The tick ---- */

static void ResetChannels(Sequence *sequence)
{
    int i;

    for (i = 0; i < CHANNEL_COUNT; i++) {
        sequence->programs[i] = i;
        sequence->pans[i] = 64;
        sequence->volumes[i] = 127;
    }
    sequence->channel = 0;
    sequence->status = 0;
    sequence->loopWaits = sequence->loopIsOn = sequence->loopCount = 0;
    sequence->selector = 0;
    sequence->registeredCount = sequence->otherCount = 0;
    sequence->passes = 0;
}

static void StopSequence(int number)
{
    Sequence *sequence = &sSequences[number];

    SequenceKeyOff(number);
    sDamper = 0;
    ResetChannels(sequence);
    sequence->wait = sequence->firstWait;
    sequence->tempo = sequence->firstTempo;
    sequence->step = sequence->firstStep;
    sequence->data = sequence->loop = sequence->start;
    sequence->flags = 0;
}

/* One bit for each sequence that is open, or that the table does not have. */
static unsigned int sSequencesUsed;
static int sTableSize;

/* The function SsSeqCalledTbyT: the work of the library in each vertical blank. */
static void Tick(void)
{
    int i;

    Flush();
    for (i = 0; i < sTableSize; i++) {
        Sequence *sequence = &sSequences[i];

        if (!(sSequencesUsed >> i & 1)) {
            continue;
        }
        if (sequence->flags & PLAYS) {
            PlaySequence(i);
            if (sequence->flags & RISES) {
                Fade(i, RISES);
            }
            if (sequence->flags & FALLS) {
                Fade(i, FALLS);
            }
        }
        if (sequence->flags & PAUSES) {
            SequenceKeyOff(i);
            sequence->flags &= ~(unsigned int)PAUSES;
        }
        sequence->flags &= ~(unsigned int)REPLAYS;
        if (sequence->flags & STOPS) {
            StopSequence(i);
        }
    }
}

/* ---- The VABs ---- */

short Psx_SsVabOpenHead(unsigned char *head, int vab)
{
    const char *error;
    int slot;

    vab = (short)vab;
    if (sInTransfer) {
        Sound_Log("SsVabOpenHead(0x%08X, %d) = -1: the transfer of another VAB is not complete",
            Ps1_AddressOf(head), vab);
        return -1;
    }
    slot = FindSlot(vab);
    error = slot < 0 ? "the slot is not free" : OpenHead(head, slot);
    if (error != NULL) {
        Sound_Log("SsVabOpenHead(0x%08X, %d) = -1: %s", Ps1_AddressOf(head), vab, error);
        return -1;
    }
    sInTransfer = 1;
    sVabs[slot].state = VAB_HEAD_ONLY;
    Sound_Log("SsVabOpenHead(0x%08X, %d) = %d: 0x%X bytes at 0x%05X of the sound memory", Ps1_AddressOf(head), vab,
        slot, sVabs[slot].size, sVabs[slot].address);
    return (short)slot;
}

short Psx_SsVabTransBody(unsigned char *body, int vab)
{
    vab = (short)vab;
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_HEAD_ONLY) {
        sInTransfer = 0;
        Sound_Log("SsVabTransBody(0x%08X, %d) = -1: SsVabOpenHead did not open this VAB", Ps1_AddressOf(body), vab);
        return -1;
    }
    Sound_WriteRam(sVabs[vab].address, body, sVabs[vab].bodySize);
    sVabs[vab].state = VAB_READY;
    Sound_Log("SsVabTransBody(0x%08X, %d) = %d", Ps1_AddressOf(body), vab, vab);
    return (short)vab;
}

/* The transfer takes no time here, so it is complete at the first call. The time
   on the PS1 was not measured. */
short Psx_SsVabTransCompleted(int wait)
{
    sInTransfer = 0;
    Sound_Log("SsVabTransCompleted(%d) = 1", (short)wait);
    return 1;
}

void Psx_SsVabClose(int vab)
{
    vab = (short)vab;
    if (vab < 0 || vab >= VAB_COUNT || sVabs[vab].state != VAB_READY) {
        Sound_Log("SsVabClose(%d): this VAB is not ready, so the library does nothing", vab);
        return;
    }
    sVabs[vab].state = VAB_FREE;
    sVabs[vab].size = 0;
    Sound_Log("SsVabClose(%d)", vab);
}

/* ---- The functions for the sequences ---- */

/* The library uses a sequence number with no check, and then it reads and writes
   at a wrong place. The game does not do that, so this stops. */
static int CheckSequence(const char *name, int sequence)
{
    sequence = (short)sequence;
    if (sequence < 0 || sequence >= sTableSize) {
        Platform_Stop("The game called %s with the sequence %d. The table has %d.", name, sequence, sTableSize);
    }
    return sequence;
}

/* The state of a sequence that is not open. */
static void FreeSequence(Sequence *sequence)
{
    sequence->flags = 0;
    sequence->fadeVolume = sequence->fadeTime = sequence->fadeAt = sequence->fadeDone = 0;
    sequence->left = sequence->right = 127;
}

/* The library keeps its state in TABLE, with PS1 addresses in it. A host pointer
   does not fit there, and no game code reads it. So TABLE does not change. */
void Psx_SsSetTableSize(void *table, int sequences, int parts)
{
    int i;

    (void)table;
    sequences = (short)sequences;
    if (sequences < 0 || sequences > SEQUENCE_COUNT || (short)parts != 1) {
        Platform_Stop("The game called SsSetTableSize with %d sequences and %d parts. The limits are %d and 1.",
                      sequences, (short)parts, SEQUENCE_COUNT);
    }
    sTableSize = sequences;
    for (i = sequences; i < SEQUENCE_COUNT; i++) {
        sSequencesUsed |= 1u << i;
    }
    for (i = 0; i < sequences; i++) {
        FreeSequence(&sSequences[i]);
    }
    Sound_Log("SsSetTableSize(%d, %d)", sequences, (short)parts);
}

/* The header has the resolution and the tempo. The first event is after it. */
static void OpenSequence(Sequence *sequence, const unsigned char *data)
{
    unsigned int length = (unsigned int)data[10] << 16 | (unsigned int)data[11] << 8 | data[12];
    unsigned int tempo;

    if (length == 0) {
        Platform_Stop("A sequence has a wrong tempo.");
    }
    sequence->resolution = (short)(data[8] << 8 | data[9]);
    tempo = 60000000 / length;
    if (60000000 % length > length / 2) {
        tempo++; /* only the first tempo is rounded */
    }
    sequence->data = data + 15;
    ReadWait(sequence);
    sequence->start = sequence->loop = sequence->data;
    sequence->firstWait = sequence->wait;
    SetStep(sequence, tempo);
    sequence->firstTempo = tempo;
    sequence->firstStep = sequence->step;
    sequence->loops = 1;
}

short Psx_SsSeqOpen(unsigned char *data, int vab)
{
    Sequence *sequence;
    int number = 0;

    vab = (short)vab;
    while (number < SEQUENCE_COUNT && (sSequencesUsed >> number & 1)) {
        number++;
    }
    if (number == SEQUENCE_COUNT) {
        Sound_Log("SsSeqOpen(0x%08X, %d) = -1: all sequences are open", Ps1_AddressOf(data), vab);
        return -1;
    }
    CheckSequence("SsSeqOpen", number); /* it stops if the game gave no table */
    sSequencesUsed |= 1u << number;
    sequence = &sSequences[number];
    sequence->vab = (signed char)vab;
    sequence->mute = 0;
    sequence->data = NULL;
    ResetChannels(sequence);
    if (data[0] != 'S' && data[0] != 'p') {
        /* The library prints an error, but its result is the number. */
        Sound_Log("SsSeqOpen(0x%08X, %d) = %d: the data is not a sequence", Ps1_AddressOf(data), vab, number);
        return (short)number;
    }
    if (data[7] != 1) {
        /* The library does not free the sequence here. */
        Sound_Log("SsSeqOpen(0x%08X, %d) = -1: the version of the sequence is not 1", Ps1_AddressOf(data), vab);
        return -1;
    }
    OpenSequence(sequence, data);
    Sound_Log("SsSeqOpen(0x%08X, %d) = %d", Ps1_AddressOf(data), vab, number);
    return (short)number;
}

void Psx_SsSeqClose(int sequence)
{
    sequence = CheckSequence("SsSeqClose", sequence);
    Sound_Log("SsSeqClose(%d)", sequence);
    SetSequenceVolume(sequence, 0, 0);
    SequenceKeyOff(sequence);
    sSequencesUsed &= ~(1u << sequence);
    FreeSequence(&sSequences[sequence]);
}

/* MODE 1 plays, and MODE 0 is a pause at the start. COUNT is the number of passes, and 0 has
   no end. */
void Psx_SsSeqPlay(int sequence, int mode, int count)
{
    Sequence *score;

    sequence = CheckSequence("SsSeqPlay", sequence);
    mode = (signed char)mode;
    count = (short)count;
    Sound_Log("SsSeqPlay(%d, %d, %d)", sequence, mode, count);
    score = &sSequences[sequence];
    if (score->data == NULL) {
        Platform_Stop("The game plays the sequence %d, but its data is not a sequence.", sequence);
    }
    score->data = score->loop = score->start;
    score->flags &= ~(unsigned int)(HAS_ENDED | STOPS);
    score->loops = (signed char)count;
    if (mode == 1) {
        score->flags |= PLAYS;
        score->passes = 0;
        SetSequenceVolume(sequence, score->left, score->right);
    } else if (mode == 0) {
        score->flags |= PAUSES;
    }
}

void Psx_SsSeqPause(int sequence)
{
    sequence = CheckSequence("SsSeqPause", sequence);
    Sound_Log("SsSeqPause(%d)", sequence);
    sSequences[sequence].flags &= ~(unsigned int)(PLAYS | REPLAYS);
    sSequences[sequence].flags |= PAUSES;
}

void Psx_SsSeqReplay(int sequence)
{
    Sequence *score;

    sequence = CheckSequence("SsSeqReplay", sequence);
    Sound_Log("SsSeqReplay(%d)", sequence);
    score = &sSequences[sequence];
    if (!(score->flags & (HAS_ENDED | STOPS))) {
        score->flags = (score->flags & ~(unsigned int)PAUSES) | REPLAYS | PLAYS;
    }
}

/* The library changes the notes now only if the sequence plays and has no fade. */
void Psx_SsSeqSetVol(int sequence, int left, int right)
{
    sequence = CheckSequence("SsSeqSetVol", sequence);
    Sound_Log("SsSeqSetVol(%d, %d, %d)", sequence, (short)left, (short)right);
    if (sSequences[sequence].flags == PLAYS) {
        SetSequenceVolume(sequence, left, right);
    } else {
        sSequences[sequence].left = left & 0xFFFF;
        sSequences[sequence].right = right & 0xFFFF;
    }
}

void Psx_SsSeqSetCrescendo(int sequence, int volume, int time)
{
    Sequence *score;

    sequence = CheckSequence("SsSeqSetCrescendo", sequence);
    Sound_Log("SsSeqSetCrescendo(%d, %d, %d)", sequence, (short)volume, time);
    score = &sSequences[sequence];
    StartFade(score, RiseVolume(score, (short)volume), time);
    score->flags = (score->flags | RISES) & ~(unsigned int)FALLS;
}

void Psx_SsSeqSetDecrescendo(int sequence, int volume, int time)
{
    Sequence *score;

    sequence = CheckSequence("SsSeqSetDecrescendo", sequence);
    Sound_Log("SsSeqSetDecrescendo(%d, %d, %d)", sequence, (short)volume, time);
    score = &sSequences[sequence];
    StartFade(score, FallVolume(score, (short)volume), time);
    score->flags = (score->flags | FALLS) & ~(unsigned int)RISES;
}

/* ---- The start and the end ---- */

/* SsInit, SsStart2, SsEnd and SsQuit have a critical section on the PS1, so the
   interrupts are on after each one. */
static void TurnInterruptsOn(void)
{
    Psx_EnterCriticalSection();
    Psx_ExitCriticalSection();
}

/* The function SpuInit of LIBSPU. */
static void StartChip(void)
{
    /* The library puts one block at the start of the memory. It has no sound, and it plays
       again and again. */
    unsigned char block[16];
    int i;

    memset(block, 7, sizeof(block));
    Sound_Write(SPU_MAIN_LEFT, 0);
    Sound_Write(SPU_MAIN_RIGHT, 0);
    Sound_Write(SPU_CONTROL, 0);
    Sound_Write(SPU_MAIN_LEFT, 0);
    Sound_Write(SPU_MAIN_RIGHT, 0);
    Sound_Write(SPU_TRANSFER_CONTROL, 4);
    Sound_Write(SPU_REVERB_LEFT, 0);
    Sound_Write(SPU_REVERB_RIGHT, 0);
    Sound_Write(SPU_KEY_OFF, 0xFFFF);
    Sound_Write(SPU_KEY_OFF + 2, 0xFFFF);
    WriteVoiceMask(SPU_REVERB_VOICES, 0);
    WriteVoiceMask(SPU_PITCH_MODULATION, 0);
    WriteVoiceMask(SPU_NOISE, 0);
    Sound_Write(SPU_CD_LEFT, 0);
    Sound_Write(SPU_CD_RIGHT, 0);
    Sound_Write(SPU_EXTERNAL_LEFT, 0);
    Sound_Write(SPU_EXTERNAL_RIGHT, 0);
    Sound_WriteRam(0x1000, block, sizeof(block));
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        unsigned int base = (unsigned int)i * 0x10;

        Sound_Write(base + SPU_VOICE_LEFT, 0);
        Sound_Write(base + SPU_VOICE_RIGHT, 0);
        Sound_Write(base + SPU_VOICE_PITCH, 0x3FFF);
        Sound_Write(base + SPU_VOICE_START, 0x1000 / SPU_UNIT);
        Sound_Write(base + SPU_VOICE_ADSR1, 0);
        Sound_Write(base + SPU_VOICE_ADSR2, 0);
    }
    WriteVoiceMask(SPU_KEY_ON, 0xFFFFFF);
    WriteVoiceMask(SPU_KEY_OFF, 0xFFFFFF);
    Sound_Write(SPU_CONTROL, 0xC000);
    sReverbType = 0;
    Sound_Write(SPU_REVERB_START, ReverbStart(0) / SPU_UNIT);
}

/* The functions _SsInit and _SsVmInit. */
static void ResetLibrary(void)
{
    static const unsigned short registers[8] = { 0, 0, 0x1000, 0x3000, 0xBF, 0, 0, 0 };
    unsigned int offset;
    int i;

    for (offset = 0; offset < SPU_VOICE_COUNT * 0x10; offset += 2) {
        Sound_Write(offset, registers[offset / 2 & 7]);
    }
    for (offset = SPU_MAIN_LEFT; offset < SPU_MAIN_LEFT + 0x20; offset += 2) {
        Sound_Write(offset, offset < SPU_MAIN_LEFT + 4 ? 0x3FFF : 0);
    }
    memset(sVabs, 0, sizeof(sVabs));
    memset(sRegisters, 0, sizeof(sRegisters));
    memset(&sNow, 0, sizeof(sNow));
    memset(sSequences, 0, sizeof(sSequences));
    sProgramLimit = 128;
    sInTransfer = 0;
    sSequencesUsed = 0;
    sTableSize = 0;
    sDamper = 0;
    sIsMono = 0;
    MakePitches();
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        static const Voice free = { .age = 24, .pan = 64, .sequence = -1, .tone = 0xFF };

        sVoices[i] = free;
        ResetVoice(i);
    }
    sKeyOn = sReverbVoices = sNoiseVoices = 0;
    sKeyOff &= 0xFF0000; /* the library clears only the low half (measured) */
    Flush();
}

void Psx_SsInit(void)
{
    Psx_ResetCallback();
    Sound_Start();
    StartChip();
    TurnInterruptsOn();
    ResetLibrary();
    if (!Version_IsJp()) {
        /* LIBSND 4.3 clears the memory for the largest reverb. */
        ClearReverbMemory(7);
    }
    Sound_Log("SsInit()");
}

/* Mode 1 is one tick in each vertical blank. The other modes use a timer. */
void Psx_SsSetTickMode(int mode)
{
    if (mode != 1) {
        Platform_Stop("The game called SsSetTickMode with the mode %d. Only mode 1 is ready.", mode);
    }
    Sound_Log("SsSetTickMode(%d)", mode);
}

void Psx_SsStart2(void)
{
    Psx_EnterCriticalSection();
    Clock_SetCallback(CALLBACK_SLOT, Tick);
    Psx_ExitCriticalSection();
    Sound_Log("SsStart2()");
}

void Psx_SsEnd(void)
{
    Psx_EnterCriticalSection();
    Clock_SetCallback(CALLBACK_SLOT, NULL);
    Psx_ExitCriticalSection();
    Sound_Log("SsEnd()");
}

void Psx_SsQuit(void)
{
    TurnInterruptsOn();
    Sound_Log("SsQuit()");
}

/* ---- The volumes, and the sound effects ---- */

void Psx_SsSetMVol(int left, int right)
{
    Sound_Log("SsSetMVol(%d, %d)", (short)left, (short)right);
    Sound_Write(SPU_MAIN_LEFT, (unsigned int)((short)left * 129) & 0x7FFF);
    Sound_Write(SPU_MAIN_RIGHT, (unsigned int)((short)right * 129) & 0x7FFF);
}

/* INPUT 0 is the CD, and INPUT 1 is the external input. */
void Psx_SsSetSerialVol(int input, int left, int right)
{
    unsigned int offset;

    input = (signed char)input;
    left = (short)left;
    right = (short)right;
    Sound_Log("SsSetSerialVol(%d, %d, %d)", input, left, right);
    if (input != 0 && input != 1) {
        return;
    }
    offset = input == 0 ? SPU_CD_LEFT : SPU_EXTERNAL_LEFT;
    Sound_Write(offset, (unsigned int)((left < 128 ? left : 127) * 258));
    Sound_Write(offset + 2, (unsigned int)((right < 128 ? right : 127) * 258));
}

void Psx_SsSetMono(void)
{
    Sound_Log("SsSetMono()");
    sIsMono = 1;
}

void Psx_SsSetStereo(void)
{
    Sound_Log("SsSetStereo()");
    sIsMono = 0;
}

/* PROGRAM has the VAB in its high byte, and PITCH has the note there. The two volumes give
   the velocity and the pan. The library gives the voices as its result. The game does not
   read them, so the function has no result here. */
void Psx_SsVoKeyOn(int program, int pitch, int left, int right)
{
    int pan = 64, velocity;

    left &= 0xFFFF;
    right &= 0xFFFF;
    velocity = left;
    Sound_Log("SsVoKeyOn(0x%X, 0x%X, %d, %d)", (unsigned int)program, (unsigned int)pitch, left, right);
    if (right < left) {
        pan = right * 64 / left;
    } else if (left < right) {
        velocity = right;
        pan = 127 - left * 64 / right;
    }
    KeyOn(EFFECT, (short)((unsigned int)program >> 8), program & 0xFF, (int)((unsigned int)pitch >> 8 & 0xFFFF),
          velocity, pan);
}

void Psx_SsVoKeyOff(int program, int pitch)
{
    Sound_Log("SsVoKeyOff(0x%X, 0x%X)", (unsigned int)program, (unsigned int)pitch);
    KeyOff(EFFECT, (short)((unsigned int)program >> 8), program & 0xFF, (int)((unsigned int)pitch >> 8 & 0xFFFF));
}

void Psx_SsUtAllKeyOff(int mode)
{
    int i;

    Sound_Log("SsUtAllKeyOff(%d)", (short)mode);
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        Voice *voice = &sVoices[i];

        voice->age = 24;
        voice->envelope = 0;
        voice->sequence = 0xFF;
        voice->bank = 0;
        voice->program = 0;
        voice->tone = 0xFF;
        ResetVoice(i);
    }
}

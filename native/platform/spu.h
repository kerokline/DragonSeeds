#ifndef SPU_H
#define SPU_H
/*
 * A model of the sound chip of the PS1 (the SPU): 24 voices, the envelopes, the
 * noise, the reverb, the CD input and the mix, at 44,100 samples a second.
 *
 * It is a C port of the SPU model of BreathOfFire3PCPort (src/audio/spu.cpp).
 * Its owner is the owner of this project, and gave it to this project under the
 * MIT license on 2026-12-23. That model was written from the public description
 * of the hardware (psx-spx, the SPU chapter), with no code of an emulator, and
 * was measured against recordings from an emulator. The CD input is new here.
 *
 * A part of the chip that the model does not have stops the program.
 */

#define SPU_VOICE_COUNT 24
#define SPU_RAM_SIZE 0x80000u
#define SPU_RATE 44100
/* The samples from a write to KON to the key on. The old sound goes on until then. */
#define SPU_KEY_ON_DELAY 6

/* The registers, as the distance from 0x1F801C00. A voice has 0x10 bytes. */
enum {
    SPU_VOICE_LEFT = 0x0,
    SPU_VOICE_RIGHT = 0x2,
    SPU_VOICE_PITCH = 0x4,
    SPU_VOICE_START = 0x6,
    SPU_VOICE_ADSR1 = 0x8,
    SPU_VOICE_ADSR2 = 0xA,
    SPU_VOICE_ENVELOPE = 0xC,
    SPU_VOICE_LOOP = 0xE,
    SPU_MAIN_LEFT = 0x180,
    SPU_MAIN_RIGHT = 0x182,
    SPU_REVERB_LEFT = 0x184,
    SPU_REVERB_RIGHT = 0x186,
    SPU_KEY_ON = 0x188,
    SPU_KEY_OFF = 0x18C,
    SPU_PITCH_MODULATION = 0x190,
    SPU_NOISE = 0x194,
    SPU_REVERB_VOICES = 0x198,
    SPU_ENDED = 0x19C,
    SPU_REVERB_START = 0x1A2,
    SPU_CONTROL = 0x1AA,
    SPU_TRANSFER_CONTROL = 0x1AC,
    SPU_CD_LEFT = 0x1B0,
    SPU_CD_RIGHT = 0x1B2,
    SPU_EXTERNAL_LEFT = 0x1B4,
    SPU_EXTERNAL_RIGHT = 0x1B6,
    SPU_MAIN_NOW = 0x1B8, /* the main volume at this time, left and then right */
    SPU_REVERB_REGISTERS = 0x1C0
};

typedef struct {
    int level;
    unsigned int counter;
} SpuEnvelope;

typedef struct {
    unsigned short value; /* the register */
    SpuEnvelope now;
} SpuVolume;

typedef struct {
    SpuVolume volume[2];
    unsigned short pitch, start, adsr1, adsr2, loop;
    unsigned int address; /* the block that plays, in units of 8 bytes */
    unsigned int counter; /* bits 12 and up: the sample in the block */
    int phase;
    SpuEnvelope adsr;
    unsigned char flags; /* of the block that plays */
    int history[2];
    short samples[3 + 28]; /* the last three of the block before, and this block */
    int output;            /* after the envelope */
} SpuVoice;

typedef struct {
    unsigned short ram[SPU_RAM_SIZE / 2];
    SpuVoice voices[SPU_VOICE_COUNT];
    unsigned int keyOn, keyOff; /* written, and not done yet */
    unsigned char keyOnWait[SPU_VOICE_COUNT];
    unsigned int pitchModulation, noise, reverbVoices, ended;
    SpuVolume mainVolume[2];
    short reverbVolume[2];
    short cdVolume[2];
    unsigned short reverbStart;
    unsigned short reverb[32];
    unsigned short control;
    unsigned int reverbAddress; /* in bytes */
    unsigned int noiseLevel;
    int noiseTimer;
    unsigned int time; /* the samples since the reset */
    unsigned int capture;
    short reverbIn[2][64], reverbOut[2][64];
} Spu;

enum { SPU_ATTACK, SPU_DECAY, SPU_SUSTAIN, SPU_RELEASE, SPU_OFF };

/* All memory and all registers 0, and no voice plays. */
void Spu_Reset(Spu *spu);

/* Copy bytes to and from the sound memory, as the DMA does. */
void Spu_WriteRam(Spu *spu, unsigned int address, const void *data, unsigned int size);
void Spu_ReadRam(const Spu *spu, unsigned int address, void *data, unsigned int size);

/* Write and read one register. */
void Spu_WriteRegister(Spu *spu, unsigned int offset, unsigned int value);
unsigned int Spu_ReadRegister(const Spu *spu, unsigned int offset);

/* Make FRAMES samples in OUT, left then right. CD has the samples of the CD in the
   same form, or it is null if the CD gives no sound. */
void Spu_Render(Spu *spu, short *out, const short *cd, int frames);

/* Parts of the chip, for the test. HISTORY has the last output and the one before it. */
void Spu_DecodeBlock(const unsigned char *block, short *out, int *history);
int Spu_Interpolate(const short *samples, int index);
int Spu_GaussTable(int index);

#endif

/*
 * The model of the sound chip (spu.h). "psx-spx" is the public description of the
 * PS1 hardware (the SPU chapter). A comment names each rule that came from a
 * measurement and not from it.
 */
#include <stdint.h>
#include <string.h>

#include "platform.h"
#include "spu.h"

static int Clamp16(int value)
{
    return value < -0x8000 ? -0x8000 : value > 0x7FFF ? 0x7FFF : value;
}

static int Multiply(int a, int b)
{
    return Clamp16((a * b) >> 15);
}

/* The table of the interpolation: hardware data, from psx-spx. */
static const short sGauss[512] = {
    -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001,
    -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001, -0x001,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0002, 0x0002, 0x0002, 0x0003, 0x0003,
    0x0003, 0x0004, 0x0004, 0x0005, 0x0005, 0x0006, 0x0007, 0x0007,
    0x0008, 0x0009, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E,
    0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0015, 0x0016, 0x0018,
    0x0019, 0x001B, 0x001C, 0x001E, 0x0020, 0x0021, 0x0023, 0x0025,
    0x0027, 0x0029, 0x002C, 0x002E, 0x0030, 0x0033, 0x0035, 0x0038,
    0x003A, 0x003D, 0x0040, 0x0043, 0x0046, 0x0049, 0x004D, 0x0050,
    0x0054, 0x0057, 0x005B, 0x005F, 0x0063, 0x0067, 0x006B, 0x006F,
    0x0074, 0x0078, 0x007D, 0x0082, 0x0087, 0x008C, 0x0091, 0x0096,
    0x009C, 0x00A1, 0x00A7, 0x00AD, 0x00B3, 0x00BA, 0x00C0, 0x00C7,
    0x00CD, 0x00D4, 0x00DB, 0x00E3, 0x00EA, 0x00F2, 0x00FA, 0x0101,
    0x010A, 0x0112, 0x011B, 0x0123, 0x012C, 0x0135, 0x013F, 0x0148,
    0x0152, 0x015C, 0x0166, 0x0171, 0x017B, 0x0186, 0x0191, 0x019C,
    0x01A8, 0x01B4, 0x01C0, 0x01CC, 0x01D9, 0x01E5, 0x01F2, 0x0200,
    0x020D, 0x021B, 0x0229, 0x0237, 0x0246, 0x0255, 0x0264, 0x0273,
    0x0283, 0x0293, 0x02A3, 0x02B4, 0x02C4, 0x02D6, 0x02E7, 0x02F9,
    0x030B, 0x031D, 0x0330, 0x0343, 0x0356, 0x036A, 0x037E, 0x0392,
    0x03A7, 0x03BC, 0x03D1, 0x03E7, 0x03FC, 0x0413, 0x042A, 0x0441,
    0x0458, 0x0470, 0x0488, 0x04A0, 0x04B9, 0x04D2, 0x04EC, 0x0506,
    0x0520, 0x053B, 0x0556, 0x0572, 0x058E, 0x05AA, 0x05C7, 0x05E4,
    0x0601, 0x061F, 0x063E, 0x065C, 0x067C, 0x069B, 0x06BB, 0x06DC,
    0x06FD, 0x071E, 0x0740, 0x0762, 0x0784, 0x07A7, 0x07CB, 0x07EF,
    0x0813, 0x0838, 0x085D, 0x0883, 0x08A9, 0x08D0, 0x08F7, 0x091E,
    0x0946, 0x096F, 0x0998, 0x09C1, 0x09EB, 0x0A16, 0x0A40, 0x0A6C,
    0x0A98, 0x0AC4, 0x0AF1, 0x0B1E, 0x0B4C, 0x0B7A, 0x0BA9, 0x0BD8,
    0x0C07, 0x0C38, 0x0C68, 0x0C99, 0x0CCB, 0x0CFD, 0x0D30, 0x0D63,
    0x0D97, 0x0DCB, 0x0E00, 0x0E35, 0x0E6B, 0x0EA1, 0x0ED7, 0x0F0F,
    0x0F46, 0x0F7F, 0x0FB7, 0x0FF1, 0x102A, 0x1065, 0x109F, 0x10DB,
    0x1116, 0x1153, 0x118F, 0x11CD, 0x120B, 0x1249, 0x1288, 0x12C7,
    0x1307, 0x1347, 0x1388, 0x13C9, 0x140B, 0x144D, 0x1490, 0x14D4,
    0x1517, 0x155C, 0x15A0, 0x15E6, 0x162C, 0x1672, 0x16B9, 0x1700,
    0x1747, 0x1790, 0x17D8, 0x1821, 0x186B, 0x18B5, 0x1900, 0x194B,
    0x1996, 0x19E2, 0x1A2E, 0x1A7B, 0x1AC8, 0x1B16, 0x1B64, 0x1BB3,
    0x1C02, 0x1C51, 0x1CA1, 0x1CF1, 0x1D42, 0x1D93, 0x1DE5, 0x1E37,
    0x1E89, 0x1EDC, 0x1F2F, 0x1F82, 0x1FD6, 0x202A, 0x207F, 0x20D4,
    0x2129, 0x217F, 0x21D5, 0x222C, 0x2282, 0x22DA, 0x2331, 0x2389,
    0x23E1, 0x2439, 0x2492, 0x24EB, 0x2545, 0x259E, 0x25F8, 0x2653,
    0x26AD, 0x2708, 0x2763, 0x27BE, 0x281A, 0x2876, 0x28D2, 0x292E,
    0x298B, 0x29E7, 0x2A44, 0x2AA1, 0x2AFF, 0x2B5C, 0x2BBA, 0x2C18,
    0x2C76, 0x2CD4, 0x2D33, 0x2D91, 0x2DF0, 0x2E4F, 0x2EAE, 0x2F0D,
    0x2F6C, 0x2FCC, 0x302B, 0x308B, 0x30EA, 0x314A, 0x31AA, 0x3209,
    0x3269, 0x32C9, 0x3329, 0x3389, 0x33E9, 0x3449, 0x34A9, 0x3509,
    0x3569, 0x35C9, 0x3629, 0x3689, 0x36E8, 0x3748, 0x37A8, 0x3807,
    0x3867, 0x38C6, 0x3926, 0x3985, 0x39E4, 0x3A43, 0x3AA2, 0x3B00,
    0x3B5F, 0x3BBD, 0x3C1B, 0x3C79, 0x3CD7, 0x3D35, 0x3D92, 0x3DEF,
    0x3E4C, 0x3EA9, 0x3F05, 0x3F62, 0x3FBD, 0x4019, 0x4074, 0x40D0,
    0x412A, 0x4185, 0x41DF, 0x4239, 0x4292, 0x42EB, 0x4344, 0x439C,
    0x43F4, 0x444C, 0x44A3, 0x44FA, 0x4550, 0x45A6, 0x45FC, 0x4651,
    0x46A6, 0x46FA, 0x474E, 0x47A1, 0x47F4, 0x4846, 0x4898, 0x48E9,
    0x493A, 0x498A, 0x49D9, 0x4A29, 0x4A77, 0x4AC5, 0x4B13, 0x4B5F,
    0x4BAC, 0x4BF7, 0x4C42, 0x4C8D, 0x4CD7, 0x4D20, 0x4D68, 0x4DB0,
    0x4DF7, 0x4E3E, 0x4E84, 0x4EC9, 0x4F0E, 0x4F52, 0x4F95, 0x4FD7,
    0x5019, 0x505A, 0x509A, 0x50DA, 0x5118, 0x5156, 0x5194, 0x51D0,
    0x520C, 0x5247, 0x5281, 0x52BA, 0x52F3, 0x532A, 0x5361, 0x5397,
    0x53CC, 0x5401, 0x5434, 0x5467, 0x5499, 0x54CA, 0x54FA, 0x5529,
    0x5558, 0x5585, 0x55B2, 0x55DE, 0x5609, 0x5632, 0x565B, 0x5684,
    0x56AB, 0x56D1, 0x56F6, 0x571B, 0x573E, 0x5761, 0x5782, 0x57A3,
    0x57C3, 0x57E2, 0x57FF, 0x581C, 0x5838, 0x5853, 0x586D, 0x5886,
    0x589E, 0x58B5, 0x58CB, 0x58E0, 0x58F4, 0x5907, 0x5919, 0x592A,
    0x593A, 0x5949, 0x5958, 0x5965, 0x5971, 0x597C, 0x5986, 0x598F,
    0x5997, 0x599E, 0x59A4, 0x59A9, 0x59AD, 0x59B0, 0x59B2, 0x59B3,
};

/* The filter between 44,100 and 22,050 samples a second, on the two sides of the reverb. */
static const int sReverbFilter[39] = {
    -0x0001, 0x0000, 0x0002, 0x0000, -0x000A, 0x0000, 0x0023, 0x0000,
    -0x0067, 0x0000, 0x010A, 0x0000, -0x0268, 0x0000, 0x0534, 0x0000,
    -0x0B90, 0x0000, 0x2806, 0x4000, 0x2806, 0x0000, -0x0B90, 0x0000,
    0x0534, 0x0000, -0x0268, 0x0000, 0x010A, 0x0000, -0x0067, 0x0000,
    0x0023, 0x0000, -0x000A, 0x0000, 0x0002, 0x0000, -0x0001,
};

static const int sFilterOld[5] = { 0, 60, 115, 98, 122 };
static const int sFilterOlder[5] = { 0, 0, -52, -55, -60 };

/* ---- The envelope: one operation for the voices and for the volumes ---- */

typedef struct {
    int exponential;
    int down;
    int negative; /* only for a volume */
    int shift;
    int step;
    int never; /* all bits of the rate are 1: the level does not change */
} EnvelopeRate;

/* The result is 1 if the level had a step. */
static int StepEnvelope(SpuEnvelope *envelope, const EnvelopeRate *rate)
{
    int step = 7 - rate->step;
    int count = rate->shift > 11 ? 0x8000 >> (rate->shift - 11) : 0x8000;

    if (rate->down != rate->negative) {
        step = ~step;
    }
    if (rate->shift < 11) {
        step *= 1 << (11 - rate->shift);
    }
    if (rate->exponential && !rate->down && envelope->level > 0x6000) {
        if (rate->shift < 10) {
            step >>= 2;
        } else if (rate->shift >= 11) {
            count >>= 2;
        } else {
            step >>= 1;
            count >>= 1;
        }
    } else if (rate->exponential && rate->down) {
        step = (step * envelope->level) >> 15;
    }
    if (!rate->never && count < 1) {
        count = 1;
    }
    envelope->counter += (unsigned int)count;
    if (!(envelope->counter & 0x8000)) {
        return 0;
    }
    envelope->counter &= 0x7FFF;
    envelope->level += step;
    if (!rate->down) {
        envelope->level = Clamp16(envelope->level);
    } else if (rate->negative) {
        envelope->level = envelope->level < -0x8000 ? -0x8000 : envelope->level > 0 ? 0 : envelope->level;
    } else if (envelope->level < 0) {
        envelope->level = 0;
    }
    return 1;
}

static void StepVolume(SpuVolume *volume)
{
    unsigned int value = volume->value;
    EnvelopeRate rate;

    if (!(value & 0x8000)) {
        return;
    }
    rate.exponential = (value & 0x4000) != 0;
    rate.down = (value & 0x2000) != 0;
    rate.negative = (value & 0x1000) != 0;
    rate.shift = value >> 2 & 0x1F;
    rate.step = value & 3;
    rate.never = (value & 0x7F) == 0x7F;
    StepEnvelope(&volume->now, &rate);
}

/* The phase changes after the step that reaches the level, and then the counter starts again. */
static void StepAdsr(SpuVoice *voice)
{
    unsigned int adsr1 = voice->adsr1, adsr2 = voice->adsr2;
    EnvelopeRate rate = { 0, 0, 0, 0, 0, 0 };

    switch (voice->phase) {
    case SPU_ATTACK:
        rate.exponential = (adsr1 & 0x8000) != 0;
        rate.shift = adsr1 >> 10 & 0x1F;
        rate.step = adsr1 >> 8 & 3;
        rate.never = (adsr1 >> 8 & 0x7F) == 0x7F;
        break;
    case SPU_DECAY:
        rate.exponential = 1;
        rate.down = 1;
        rate.shift = adsr1 >> 4 & 0xF;
        break;
    case SPU_SUSTAIN:
        rate.exponential = (adsr2 & 0x8000) != 0;
        rate.down = (adsr2 & 0x4000) != 0;
        rate.shift = adsr2 >> 8 & 0x1F;
        rate.step = adsr2 >> 6 & 3;
        rate.never = (adsr2 >> 6 & 0x7F) == 0x7F;
        break;
    case SPU_RELEASE:
        rate.exponential = (adsr2 & 0x20) != 0;
        rate.down = 1;
        rate.shift = adsr2 & 0x1F;
        rate.never = rate.shift == 0x1F;
        break;
    default:
        return;
    }
    if (!StepEnvelope(&voice->adsr, &rate)) {
        return;
    }
    if (voice->phase == SPU_ATTACK && voice->adsr.level >= 0x7FFF) {
        voice->phase = SPU_DECAY;
        voice->adsr.counter = 0;
    } else if (voice->phase == SPU_DECAY && voice->adsr.level <= (int)((adsr1 & 0xF) + 1) * 0x800) {
        voice->phase = SPU_SUSTAIN;
        voice->adsr.counter = 0;
    } else if (voice->phase == SPU_RELEASE && voice->adsr.level <= 0) {
        voice->phase = SPU_OFF;
    }
}

/* ---- The memory and the registers ---- */

void Spu_Reset(Spu *spu)
{
    int i;

    memset(spu, 0, sizeof(*spu));
    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        spu->voices[i].phase = SPU_OFF;
    }
}

static void CheckRam(unsigned int address, unsigned int size)
{
    if (address >= SPU_RAM_SIZE || size > SPU_RAM_SIZE - address) {
        Platform_Stop("The program used 0x%X bytes at 0x%05X of the sound memory. It has 0x%X bytes.", size,
                      address, SPU_RAM_SIZE);
    }
}

void Spu_WriteRam(Spu *spu, unsigned int address, const void *data, unsigned int size)
{
    const unsigned char *from = data;
    unsigned int i;

    CheckRam(address, size);
    for (i = 0; i < size; i++) {
        unsigned short *half = &spu->ram[(address + i) >> 1];

        if ((address + i) & 1) {
            *half = (unsigned short)((*half & 0x00FF) | from[i] << 8);
        } else {
            *half = (unsigned short)((*half & 0xFF00) | from[i]);
        }
    }
}

void Spu_ReadRam(const Spu *spu, unsigned int address, void *data, unsigned int size)
{
    unsigned char *to = data;
    unsigned int i;

    CheckRam(address, size);
    for (i = 0; i < size; i++) {
        to[i] = (unsigned char)(spu->ram[(address + i) >> 1] >> ((address + i) & 1) * 8);
    }
}

static void WriteVolume(SpuVolume *volume, unsigned int value)
{
    volume->value = (unsigned short)value;
    volume->now.counter = 0;
    if (!(value & 0x8000)) {
        volume->now.level = (int16_t)(value << 1);
    }
}

/* A mask of the voices has two registers: voices 0 to 15, and voices 16 to 23. */
static void WriteMask(unsigned int *mask, unsigned int high, unsigned int value)
{
    *mask = high ? (*mask & 0xFFFF) | (value & 0xFF) << 16 : (*mask & 0xFF0000) | value;
}

static void WriteVoice(SpuVoice *voice, unsigned int offset, unsigned int value)
{
    switch (offset) {
    case SPU_VOICE_LEFT: WriteVolume(&voice->volume[0], value); break;
    case SPU_VOICE_RIGHT: WriteVolume(&voice->volume[1], value); break;
    case SPU_VOICE_PITCH: voice->pitch = (unsigned short)value; break;
    case SPU_VOICE_START: voice->start = (unsigned short)value; break;
    case SPU_VOICE_ADSR1: voice->adsr1 = (unsigned short)value; break;
    case SPU_VOICE_ADSR2: voice->adsr2 = (unsigned short)value; break;
    case SPU_VOICE_LOOP: voice->loop = (unsigned short)value; break;
    case SPU_VOICE_ENVELOPE: voice->adsr.level = (int16_t)value; break;
    default: Platform_Stop("The program wrote the register 0x%X of a voice. It is not correct.", offset);
    }
}

void Spu_WriteRegister(Spu *spu, unsigned int offset, unsigned int value)
{
    unsigned int high = offset >> 1 & 1;

    value &= 0xFFFF;
    if (!(offset & 1) && offset < 0x10 * SPU_VOICE_COUNT) {
        WriteVoice(&spu->voices[offset >> 4], offset & 0xF, value);
        return;
    }
    if (!(offset & 1) && offset >= SPU_REVERB_REGISTERS && offset < SPU_REVERB_REGISTERS + 0x40) {
        spu->reverb[(offset - SPU_REVERB_REGISTERS) >> 1] = (unsigned short)value;
        return;
    }
    switch (offset) {
    case SPU_MAIN_LEFT:
    case SPU_MAIN_RIGHT: WriteVolume(&spu->mainVolume[high], value); break;
    case SPU_REVERB_LEFT:
    case SPU_REVERB_RIGHT: spu->reverbVolume[high] = (int16_t)value; break;
    case SPU_KEY_ON:
    case SPU_KEY_ON + 2: spu->keyOn |= high ^ (SPU_KEY_ON >> 1 & 1) ? (value & 0xFF) << 16 : value; break;
    case SPU_KEY_OFF:
    case SPU_KEY_OFF + 2: spu->keyOff |= high ^ (SPU_KEY_OFF >> 1 & 1) ? (value & 0xFF) << 16 : value; break;
    case SPU_PITCH_MODULATION:
    case SPU_PITCH_MODULATION + 2:
        WriteMask(&spu->pitchModulation, high, value);
        spu->pitchModulation &= 0xFFFFFE; /* voice 0 has no voice before it */
        break;
    case SPU_NOISE:
    case SPU_NOISE + 2: WriteMask(&spu->noise, high, value); break;
    case SPU_REVERB_VOICES:
    case SPU_REVERB_VOICES + 2: WriteMask(&spu->reverbVoices, high, value); break;
    case SPU_REVERB_START:
        spu->reverbStart = (unsigned short)value;
        spu->reverbAddress = value * 8;
        break;
    case SPU_CONTROL:
        if (value & 0x4A) {
            Platform_Stop("The program wrote 0x%04X to the control of the sound chip. The interrupt (bit 6) "
                          "and the external input (bits 1 and 3) are not ready.", value);
        }
        spu->control = (unsigned short)value; /* bits 4 and 5 start a transfer: Spu_WriteRam does that */
        break;
    case SPU_TRANSFER_CONTROL:
        if (value != 4) {
            Platform_Stop("The program wrote 0x%04X to the transfer control of the sound chip. Only 4 is ready.",
                          value);
        }
        break;
    case SPU_CD_LEFT:
    case SPU_CD_RIGHT: spu->cdVolume[high] = (int16_t)value; break;
    case SPU_ENDED:
    case SPU_ENDED + 2: WriteMask(&spu->ended, high, value); break;
    case SPU_EXTERNAL_LEFT:
    case SPU_EXTERNAL_RIGHT: break; /* the external input is always off, so its volume has no effect */
    default: Platform_Stop("The program wrote the register 0x%03X of the sound chip. It is not ready.", offset);
    }
}

unsigned int Spu_ReadRegister(const Spu *spu, unsigned int offset)
{
    if (offset < 0x10 * SPU_VOICE_COUNT) {
        const SpuVoice *voice = &spu->voices[offset >> 4];

        switch (offset & 0xF) {
        case SPU_VOICE_LEFT: return voice->volume[0].value;
        case SPU_VOICE_RIGHT: return voice->volume[1].value;
        case SPU_VOICE_PITCH: return voice->pitch;
        case SPU_VOICE_START: return voice->start;
        case SPU_VOICE_ADSR1: return voice->adsr1;
        case SPU_VOICE_ADSR2: return voice->adsr2;
        case SPU_VOICE_ENVELOPE: return (unsigned short)voice->adsr.level;
        case SPU_VOICE_LOOP: return voice->loop;
        default: break;
        }
    }
    switch (offset) {
    case SPU_ENDED: return spu->ended & 0xFFFF;
    case SPU_ENDED + 2: return spu->ended >> 16;
    case SPU_CONTROL: return spu->control;
    case SPU_MAIN_NOW:
    case SPU_MAIN_NOW + 2: return (unsigned short)spu->mainVolume[offset >> 1 & 1].now.level;
    case SPU_NOISE: return spu->noise & 0xFFFF;
    case SPU_NOISE + 2: return spu->noise >> 16;
    default: break;
    }
    Platform_Stop("The program read the register 0x%03X of the sound chip. It is not ready.", offset);
}

/* ---- The voices ---- */

/*
 * Decode one block of 16 bytes. A shift of 13 to 15 is a shift of 9. The sum of the
 * filter has no "+ 32" before its shift: with it, the output was farther from the
 * recordings (BreathOfFire3PCPort, docs/spu-model.md, R1).
 */
void Spu_DecodeBlock(const unsigned char *block, short *out, int *history)
{
    int shift = (block[0] & 0xF) > 12 ? 9 : block[0] & 0xF;
    int filter = block[0] >> 4 & 7;
    int old = history[0], older = history[1], i;

    if (filter > 4) {
        Platform_Stop("A sound has a block with the filter %d. The sound chip has the filters 0 to 4.", filter);
    }
    for (i = 0; i < 28; i++) {
        int nibble = block[2 + (i >> 1)] >> (i & 1) * 4 & 0xF;
        int sample = (int16_t)(nibble << 12) >> shift;

        sample = Clamp16(sample + ((old * sFilterOld[filter] + older * sFilterOlder[filter]) >> 6));
        out[i] = (short)sample;
        older = old;
        old = sample;
    }
    history[0] = old;
    history[1] = older;
}

int Spu_GaussTable(int index)
{
    return sGauss[index & 0x1FF];
}

/* SAMPLES has the oldest sample first. The chip shifts each product. */
int Spu_Interpolate(const short *samples, int index)
{
    return ((sGauss[0x0FF - index] * samples[0]) >> 15) + ((sGauss[0x1FF - index] * samples[1]) >> 15) +
           ((sGauss[0x100 + index] * samples[2]) >> 15) + ((sGauss[index] * samples[3]) >> 15);
}

static void LoadBlock(Spu *spu, SpuVoice *voice)
{
    unsigned char block[16];
    unsigned int address = voice->address * 8 & (SPU_RAM_SIZE - 1);
    int i;

    for (i = 0; i < 16; i += 2) {
        unsigned int half = spu->ram[((address + i) & (SPU_RAM_SIZE - 1)) >> 1];

        block[i] = (unsigned char)half;
        block[i + 1] = (unsigned char)(half >> 8);
    }
    voice->flags = block[1];
    if (voice->flags & 4) {
        voice->loop = (unsigned short)voice->address;
    }
    /* A voice that is off goes on through the memory, and it can find bytes that are not a
       sound. Nobody can hear them. */
    if ((block[0] >> 4 & 7) > 4 && voice->phase >= SPU_RELEASE && voice->adsr.level == 0) {
        memset(&voice->samples[3], 0, 28 * sizeof(voice->samples[0]));
        voice->history[0] = voice->history[1] = 0;
        return;
    }
    Spu_DecodeBlock(block, &voice->samples[3], voice->history);
}

static void EndBlock(Spu *spu, int number)
{
    SpuVoice *voice = &spu->voices[number];

    if (voice->flags & 1) {
        spu->ended |= 1u << number;
        voice->address = voice->loop;
        if (!(voice->flags & 2)) {
            voice->phase = SPU_RELEASE;
            voice->adsr.level = 0;
            voice->adsr.counter = 0;
        }
    } else {
        voice->address = (voice->address + 2) & 0xFFFF;
    }
    memcpy(voice->samples, &voice->samples[28], 3 * sizeof(voice->samples[0]));
    LoadBlock(spu, voice);
}

/* The counter starts at the sample 3: measured (docs/spu-model.md of BreathOfFire3PCPort, R18). */
static void KeyOn(Spu *spu, int number)
{
    SpuVoice *voice = &spu->voices[number];

    voice->address = voice->start;
    voice->counter = 3u << 12;
    voice->phase = SPU_ATTACK;
    voice->adsr.level = 0;
    voice->adsr.counter = 0;
    voice->history[0] = voice->history[1] = 0;
    memset(voice->samples, 0, 3 * sizeof(voice->samples[0]));
    LoadBlock(spu, voice);
    spu->ended &= ~(1u << number);
}

/* A key off acts at the next sample. A key on acts SPU_KEY_ON_DELAY samples after its
   write: measured (R19). */
static void DoKeys(Spu *spu)
{
    int i;

    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        if (spu->keyOn >> i & 1) {
            spu->keyOnWait[i] = SPU_KEY_ON_DELAY + 1;
        }
        if ((spu->keyOff >> i & 1) && spu->voices[i].phase < SPU_RELEASE) {
            spu->voices[i].phase = SPU_RELEASE;
            spu->voices[i].adsr.counter = 0;
        }
        if (spu->keyOnWait[i] != 0 && --spu->keyOnWait[i] == 0) {
            KeyOn(spu, i);
        }
    }
    spu->keyOn = spu->keyOff = 0;
}

static void StepNoise(Spu *spu)
{
    unsigned int level = spu->noiseLevel;
    int reload = 0x20000 >> (spu->control >> 10 & 0xF);

    spu->noiseTimer -= (spu->control >> 8 & 3) + 4;
    if (spu->noiseTimer < 0) {
        spu->noiseLevel = (level << 1 | ((level >> 15 ^ level >> 12 ^ level >> 11 ^ level >> 10 ^ 1) & 1)) & 0xFFFF;
        spu->noiseTimer += reload;
        if (spu->noiseTimer < 0) {
            spu->noiseTimer += reload;
        }
    }
}

/* Add one sample of a voice to the sums DRY and WET. BEFORE is the output of the voice before it. */
static void StepVoice(Spu *spu, int number, int before, int *dry, int *wet)
{
    SpuVoice *voice = &spu->voices[number];
    int output = 0, step = voice->pitch, side;

    if (voice->adsr.level != 0) {
        if (spu->noise >> number & 1) {
            output = (int16_t)spu->noiseLevel;
        } else {
            output = Spu_Interpolate(&voice->samples[voice->counter >> 12], voice->counter >> 4 & 0xFF);
        }
        output = (output * voice->adsr.level) >> 15;
    }
    voice->output = output;
    StepAdsr(voice);
    for (side = 0; side < 2; side++) {
        int sample = (output * voice->volume[side].now.level) >> 15;

        StepVolume(&voice->volume[side]);
        dry[side] += sample;
        if (spu->reverbVoices >> number & 1) {
            wet[side] += sample;
        }
    }
    if (spu->pitchModulation >> number & 1) {
        step = (((int16_t)voice->pitch * (before + 0x8000)) >> 15) & 0xFFFF;
    }
    voice->counter += step > 0x3FFF ? 0x4000 : step;
    if (voice->counter >= 28u << 12) {
        voice->counter -= 28u << 12;
        EndBlock(spu, number);
    }
}

/* ---- The reverb ---- */

/* The numbers of the reverb registers. The names are those of psx-spx. */
enum {
    dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL,
    vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1, mLCOMB2, mRCOMB2,
    dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4,
    dLDIFF, dRDIFF, mLAPF1, mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN
};

/* The place in the work area, from the start address to the end of the memory. */
static unsigned short *ReverbPlace(Spu *spu, int offset)
{
    int start = spu->reverbStart * 8;
    int size = (int)SPU_RAM_SIZE - start;
    int place = ((int)spu->reverbAddress - start + offset) % size;

    return &spu->ram[((unsigned int)(start + (place < 0 ? place + size : place)) & 0x7FFFE) >> 1];
}

static int ReverbRead(Spu *spu, int offset)
{
    return (int16_t)*ReverbPlace(spu, offset);
}

static void ReverbWrite(Spu *spu, int offset, int value)
{
    if (spu->control & 0x80) {
        *ReverbPlace(spu, offset) = (unsigned short)Clamp16(value);
    }
}

/* One step of one side. The order of the reads and writes is that of psx-spx, and each
   product and each sum has 16 bits. */
static int StepReverb(Spu *spu, int side, int input)
{
    const unsigned short *reg = spu->reverb;
    int in = Multiply((int16_t)reg[vLIN + side], input);
    int wall = (int16_t)reg[vWALL], iir = (int16_t)reg[vIIR];
    int volume1 = (int16_t)reg[vAPF1], volume2 = (int16_t)reg[vAPF2];
    int same, sameBefore, other, otherBefore, comb1, comb2, comb3, comb4, all1, all2, out;

    if (reg[vIIR] == 0x8000) {
        Platform_Stop("The reverb has the value 0x8000 in vIIR. The sound chip here does not have this.");
    }
    same = ReverbRead(spu, reg[dLSAME + side] * 8);
    sameBefore = ReverbRead(spu, reg[mLSAME + side] * 8 - 2);
    other = ReverbRead(spu, reg[side ? dLDIFF : dRDIFF] * 8);
    ReverbWrite(spu, reg[mLSAME + side] * 8,
                Multiply(Clamp16(Clamp16(in + Multiply(same, wall)) - sameBefore), iir) + sameBefore);
    otherBefore = ReverbRead(spu, reg[mLDIFF + side] * 8 - 2);
    comb1 = ReverbRead(spu, reg[mLCOMB1 + side] * 8);
    ReverbWrite(spu, reg[mLDIFF + side] * 8,
                Multiply(Clamp16(Clamp16(in + Multiply(other, wall)) - otherBefore), iir) + otherBefore);
    comb2 = ReverbRead(spu, reg[mLCOMB2 + side] * 8);
    comb3 = ReverbRead(spu, reg[mLCOMB3 + side] * 8);
    comb4 = ReverbRead(spu, reg[mLCOMB4 + side] * 8);
    all1 = ReverbRead(spu, (reg[mLAPF1 + side] - reg[dAPF1]) * 8);
    all2 = ReverbRead(spu, (reg[mLAPF2 + side] - reg[dAPF2]) * 8);

    out = Multiply((int16_t)reg[vCOMB1], comb1);
    out = Clamp16(out + Multiply((int16_t)reg[vCOMB2], comb2));
    out = Clamp16(out + Multiply((int16_t)reg[vCOMB3], comb3));
    out = Clamp16(out + Multiply((int16_t)reg[vCOMB4], comb4));
    out = Clamp16(out - Multiply(volume1, all1));
    ReverbWrite(spu, reg[mLAPF1 + side] * 8, out);
    out = Clamp16(Multiply(out, volume1) + all1);
    out = Clamp16(out - Multiply(volume2, all2));
    ReverbWrite(spu, reg[mLAPF2 + side] * 8, out);
    return Clamp16(Multiply(out, volume2) + all2);
}

static int FilterReverb(const short *samples, unsigned int time)
{
    int sum = 0;
    unsigned int i;

    for (i = 0; i < 39; i++) {
        sum += sReverbFilter[i] * samples[(time - i) & 63];
    }
    return sum;
}

/* The reverb has half the rate: the left side on even samples, the right side on odd ones. */
static void DoReverb(Spu *spu, const int *wet, int *out)
{
    unsigned int time = spu->time, now = time & 63;
    int side = (int)(time & 1);

    spu->reverbIn[0][now] = (short)Clamp16(wet[0]);
    spu->reverbIn[1][now] = (short)Clamp16(wet[1]);
    spu->reverbOut[side ^ 1][now] = 0;
    spu->reverbOut[side][now] = (short)StepReverb(spu, side, Clamp16(FilterReverb(spu->reverbIn[side], time) >> 15));
    if (side == 1) {
        unsigned int next = (spu->reverbAddress + 2) & 0x7FFFE;

        spu->reverbAddress = next < spu->reverbStart * 8u ? spu->reverbStart * 8u : next;
    }
    for (side = 0; side < 2; side++) {
        out[side] = Multiply(Clamp16(FilterReverb(spu->reverbOut[side], time) >> 14), spu->reverbVolume[side]);
    }
}

/* ---- The output ---- */

void Spu_Render(Spu *spu, short *out, const short *cd, int frames)
{
    int frame, i, side;

    if (!(spu->control & 0x8000)) {
        Platform_Stop("The program asked for sound, but the sound chip is off.");
    }
    for (frame = 0; frame < frames; frame++) {
        int dry[2] = { 0, 0 }, wet[2] = { 0, 0 }, reverb[2], before = 0;

        DoKeys(spu);
        StepNoise(spu);
        for (i = 0; i < SPU_VOICE_COUNT; i++) {
            StepVoice(spu, i, before, dry, wet);
            before = spu->voices[i].output;
        }
        /* The chip writes four buffers of 0x400 bytes: the CD, and voices 1 and 3. */
        for (side = 0; side < 2; side++) {
            int sample = cd != NULL ? cd[frame * 2 + side] : 0;

            spu->ram[side * 0x200 + spu->capture] = (unsigned short)sample;
            sample = (sample * spu->cdVolume[side]) >> 15;
            if (spu->control & 1) {
                dry[side] += sample;
                if (spu->control & 4) {
                    wet[side] += sample;
                }
            }
            spu->ram[0x400 + side * 0x200 + spu->capture] = (unsigned short)Clamp16(spu->voices[1 + side * 2].output);
        }
        spu->capture = (spu->capture + 1) & 0x1FF;
        DoReverb(spu, wet, reverb);
        for (side = 0; side < 2; side++) {
            int sample = Clamp16(Clamp16(dry[side]) + reverb[side]);

            sample = Multiply(sample, spu->mainVolume[side].now.level);
            out[frame * 2 + side] = (short)(spu->control & 0x4000 ? sample : 0);
            StepVolume(&spu->mainVolume[side]);
        }
        spu->time++;
    }
}

/*
 * The compare of LIBSND (libsnd.c) with the library of the PS1.
 *
 *   sound-replay FILE
 *
 * FILE is a record from the emulator (tools/native/spu_record.lua). This program does the
 * same calls, with the same data and the same envelopes, and compares each write to the
 * sound chip: the register, the value and the order.
 *
 * It does not compare the transfers to the sound memory. The library writes the registers
 * 1A6, 1A8 and 1AC and the bits 4 and 5 of 1AA for them, and libsnd.c calls Sound_WriteRam.
 * A write to 1AA that changes no other bit is also a part of a transfer.
 *
 * On the PS1, a tick can come in the middle of a call. Then a part of the new values goes to
 * the chip in that tick, and the other part goes in the next one. Here a call has no middle.
 * So for these two ticks, the test compares the last value of each register, and all the
 * bits of the key on and the key off.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "frame_clock.h"
#include "platform.h"
#include "sound.h"
#include "spu.h"
#include "test_disc.h"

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

#define WRITE_MAX 2048
#define ENVELOPE_MAX 64
#define DEPTH_MAX 4
#define ERRORS_SHOWN 20
#define TICK "SsSeqCalledTbyT"

typedef struct {
    unsigned int offset, value;
} Write;

typedef struct {
    Write writes[WRITE_MAX];
    int count;
    unsigned int control; /* the last value of 1AA with no transfer bits */
} WriteList;

/* One call of the record. */
typedef struct {
    char name[32];
    unsigned int arguments[4];
    unsigned char *bytes;
    unsigned int size;
    int line;
    WriteList expected;
    unsigned int envelopes[ENVELOPE_MAX];
    int envelopeCount;
} Call;

static Call sCalls[DEPTH_MAX];
static const Call *sNow; /* the call that the library does now */
static int sNextEnvelope;
static WriteList sIs;
static unsigned int sNoise;
static int sErrors, sWriteCount, sLine;

static void Error(const char *text, const Call *call)
{
    if (++sErrors <= ERRORS_SHOWN) {
        printf("ERROR: line %d, %s(%x, %x, %x, %x): %s\n", call->line, call->name, call->arguments[0],
               call->arguments[1], call->arguments[2], call->arguments[3], text);
    }
}

static void Add(WriteList *list, unsigned int offset, unsigned int value)
{
    if (offset == 0x1A6 || offset == 0x1A8 || offset == SPU_TRANSFER_CONTROL) {
        return;
    }
    if (offset == SPU_CONTROL) {
        value &= ~0x30u;
        if (value == list->control) {
            return;
        }
        list->control = value;
    }
    if (list->count == WRITE_MAX) {
        printf("ERROR: a call has more than %d writes.\n", WRITE_MAX);
        exit(1);
    }
    list->writes[list->count].offset = offset;
    list->writes[list->count].value = value;
    list->count++;
}

/* ---- The sound chip of this test ---- */

void Sound_Write(unsigned int offset, unsigned int value)
{
    value &= 0xFFFF;
    if (offset == SPU_NOISE) {
        sNoise = (sNoise & 0xFFFF0000) | value;
    } else if (offset == SPU_NOISE + 2) {
        sNoise = (sNoise & 0xFFFF) | value << 16;
    }
    Add(&sIs, offset, value);
}

unsigned int Sound_Read(unsigned int offset)
{
    if (offset < SPU_VOICE_COUNT * 0x10 && (offset & 0xF) == SPU_VOICE_ENVELOPE) {
        if (sNextEnvelope == sNow->envelopeCount) {
            Error("the library reads more envelopes than the PS1.", sNow);
            return 0;
        }
        return sNow->envelopes[sNextEnvelope++];
    }
    switch (offset) {
    case SPU_CONTROL: return sIs.control;
    case SPU_NOISE: return sNoise & 0xFFFF;
    case SPU_NOISE + 2: return sNoise >> 16;
    default: break;
    }
    Platform_Stop("The library read the register 0x%03X. This test does not have it.", offset);
}

void Sound_WriteRam(unsigned int address, const void *data, unsigned int size)
{
    (void)data;
    if (address > SPU_RAM_SIZE || size > SPU_RAM_SIZE - address) {
        Error("a transfer is outside of the sound memory.", sNow);
    }
}

void Sound_Start(void) {}

/* ---- The calls ---- */

/* The result, or -2 if the function has none that the game reads. */
static int Do(const Call *call)
{
    const char *name = call->name;
    int a = (int)call->arguments[0], b = (int)call->arguments[1];
    int c = (int)call->arguments[2], d = (int)call->arguments[3];

#define IS(text) (strcmp(name, text) == 0)
    if (IS(TICK)) {
        Clock_Step();
    } else if (IS("SsInit")) {
        Psx_SsInit();
    } else if (IS("SsSetTableSize")) {
        Psx_SsSetTableSize(NULL, b, c);
    } else if (IS("SsSetTickMode")) {
        Psx_SsSetTickMode(a);
    } else if (IS("SsStart2")) {
        Psx_SsStart2();
    } else if (IS("SsEnd")) {
        Psx_SsEnd();
    } else if (IS("SsQuit")) {
        Psx_SsQuit();
    } else if (IS("SsVabOpenHead")) {
        return Psx_SsVabOpenHead(call->bytes, b);
    } else if (IS("SsVabTransBody")) {
        static unsigned char body[SPU_RAM_SIZE];

        return Psx_SsVabTransBody(body, b);
    } else if (IS("SsVabTransCompleted")) {
        return Psx_SsVabTransCompleted(a);
    } else if (IS("SsVabClose")) {
        Psx_SsVabClose(a);
    } else if (IS("SsSeqOpen")) {
        return Psx_SsSeqOpen(call->bytes, b);
    } else if (IS("SsSeqClose")) {
        Psx_SsSeqClose(a);
    } else if (IS("SsSeqPlay")) {
        Psx_SsSeqPlay(a, b, c);
    } else if (IS("SsSeqPause")) {
        Psx_SsSeqPause(a);
    } else if (IS("SsSeqReplay")) {
        Psx_SsSeqReplay(a);
    } else if (IS("SsSeqSetVol")) {
        Psx_SsSeqSetVol(a, b, c);
    } else if (IS("SsSeqSetCrescendo")) {
        Psx_SsSeqSetCrescendo(a, b, c);
    } else if (IS("SsSeqSetDecrescendo")) {
        Psx_SsSeqSetDecrescendo(a, b, c);
    } else if (IS("SsSetMVol")) {
        Psx_SsSetMVol(a, b);
    } else if (IS("SsSetSerialVol")) {
        Psx_SsSetSerialVol(a, b, c);
    } else if (IS("SsSetMono")) {
        Psx_SsSetMono();
    } else if (IS("SsSetStereo")) {
        Psx_SsSetStereo();
    } else if (IS("SsVoKeyOn")) {
        Psx_SsVoKeyOn(a, b, c, d);
    } else if (IS("SsVoKeyOff")) {
        Psx_SsVoKeyOff(a, b);
    } else if (IS("SsUtAllKeyOff")) {
        Psx_SsUtAllKeyOff(a);
    } else if (IS("SsUtSetReverbType")) {
        Psx_SsUtSetReverbType(a);
    } else if (IS("SsUtSetReverbDepth")) {
        Psx_SsUtSetReverbDepth(a, b);
    } else if (IS("SsUtReverbOn")) {
        Psx_SsUtReverbOn();
    } else {
        printf("ERROR: line %d: the record has the function %s.\n", call->line, name);
        exit(1);
    }
#undef IS
    return -2;
}

static void Compare(const Call *call)
{
    char text[128];
    int i;

    for (i = 0; i < call->expected.count || i < sIs.count; i++) {
        const Write *expected = &call->expected.writes[i], *is = &sIs.writes[i];

        if (i >= sIs.count) {
            snprintf(text, sizeof(text), "write %d is missing. The PS1 writes %03x = %04x.", i, expected->offset,
                     expected->value);
        } else if (i >= call->expected.count) {
            snprintf(text, sizeof(text), "write %d is %03x = %04x. The PS1 has no more writes.", i, is->offset,
                     is->value);
        } else if (expected->offset != is->offset || expected->value != is->value) {
            snprintf(text, sizeof(text), "write %d is %03x = %04x. The PS1 writes %03x = %04x.", i, is->offset,
                     is->value, expected->offset, expected->value);
        } else {
            sWriteCount++;
            continue;
        }
        Error(text, call);
        break; /* the writes after the first difference tell nothing */
    }
}

/* The two ticks around an interrupted call. */
#define REGISTER_COUNT 0x100

static int sSplitTicks; /* the ticks that this part must still read */
static int sSplits;
static unsigned int sSplitExpected[REGISTER_COUNT], sSplitIs[REGISTER_COUNT];

static void AddSplit(unsigned int *registers, const WriteList *list)
{
    int i;

    for (i = 0; i < list->count; i++) {
        unsigned int *place = &registers[list->writes[i].offset / 2 % REGISTER_COUNT];
        int isKey = list->writes[i].offset >= SPU_KEY_ON && list->writes[i].offset <= SPU_KEY_OFF + 2;

        *place = 0x10000 | (isKey ? *place : 0) | list->writes[i].value;
    }
}

static void CompareSplit(const Call *call)
{
    int i;

    AddSplit(sSplitExpected, &call->expected);
    AddSplit(sSplitIs, &sIs);
    if (--sSplitTicks > 0) {
        return;
    }
    for (i = 0; i < REGISTER_COUNT; i++) {
        if (sSplitExpected[i] != sSplitIs[i]) {
            char text[128];

            snprintf(text, sizeof(text), "after an interrupted call, %03x is %05x. The PS1 has %05x.", i * 2,
                     sSplitIs[i], sSplitExpected[i]);
            Error(text, call);
        }
    }
}

/* The record has the end of a call: do the call, and compare it. OUTER is the call that a
   tick interrupted, or null. */
static void EndCall(const Call *call, unsigned int expected, const Call *outer)
{
    int result;

    if (outer != NULL && strcmp(outer->name, "SsVabTransCompleted") != 0) {
        if (sSplitTicks == 0) {
            memset(sSplitExpected, 0, sizeof(sSplitExpected));
            memset(sSplitIs, 0, sizeof(sSplitIs));
        }
        sSplitTicks = 2;
        sSplits++;
    }

    sNow = call;
    sNextEnvelope = 0;
    sIs.count = 0;
    result = Do(call);
    if (result != -2 && result != (short)expected) {
        Error("the result is not that of the PS1.", call);
    }
    if (sNextEnvelope != call->envelopeCount) {
        Error("the library reads fewer envelopes than the PS1.", call);
    }
    if (sSplitTicks > 0 && strcmp(call->name, TICK) == 0) {
        CompareSplit(call);
    } else {
        Compare(call);
    }
    /* Both sides start the next call with the control of the PS1. */
    sIs.control = call->expected.control;
}

/* The bytes at the end of a line, in new memory: the library keeps the address. */
static void ReadBytes(FILE *file, Call *call)
{
    size_t room = 0;
    int next = fgetc(file);

    call->bytes = NULL;
    call->size = 0;
    while (next == ' ') {
        next = fgetc(file);
    }
    ungetc(next, file);
    while (next != '\n' && next != '\r' && next != EOF) {
        unsigned int value;

        if (fscanf(file, "%2x", &value) != 1) {
            printf("ERROR: line %d: the bytes are not correct.\n", sLine);
            exit(1);
        }
        if (call->size == room) {
            room = room * 2 + 0x1000;
            call->bytes = realloc(call->bytes, room);
            if (call->bytes == NULL) {
                puts("ERROR: there is no memory.");
                exit(1);
            }
        }
        call->bytes[call->size++] = (unsigned char)value;
        next = fgetc(file);
        ungetc(next, file);
    }
}

int main(int argc, char **argv)
{
    unsigned int control = 0x10000; /* no value of the register */
    int depth = 0, calls = 0, ticks = 0, outside = 0;
    char word[32];
    FILE *file;

    TakeDisc(&argc, &argv);
    if (argc != 2) {
        fputs("Use this command:\n    sound-replay us|jp FILE\n", stderr);
        return 2;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("ERROR: the program cannot open %s.\n", argv[1]);
        return 1;
    }
    sIs.control = control;
    while (fscanf(file, "%31s", word) == 1) {
        Call *call = &sCalls[depth > 0 ? depth - 1 : 0];
        unsigned int a, b;

        sLine++;
        if (strcmp(word, "call") == 0 && depth < DEPTH_MAX) {
            call = &sCalls[depth++];
            if (fscanf(file, "%31s %x %x %x %x", call->name, &call->arguments[0], &call->arguments[1],
                       &call->arguments[2], &call->arguments[3]) != 5) {
                break;
            }
            ReadBytes(file, call);
            call->line = sLine;
            call->expected.count = 0;
            call->expected.control = control;
            call->envelopeCount = 0;
        } else if (strcmp(word, "end") == 0 && depth > 0) {
            if (fscanf(file, "%31s %x", word, &a) != 2 || strcmp(word, call->name) != 0) {
                break;
            }
            control = call->expected.control;
            /* A tick in a call: the PS1 did it in the middle, and here it is before the call. */
            EndCall(call, a, depth > 1 ? call - 1 : NULL);
            calls++;
            ticks += strcmp(word, TICK) == 0;
            depth--;
            if (depth > 0) {
                sCalls[depth - 1].expected.control = control;
            }
        } else if (strcmp(word, "envelope") == 0 && depth > 0 && call->envelopeCount < ENVELOPE_MAX) {
            if (fscanf(file, "%x", &call->envelopes[call->envelopeCount++]) != 1) {
                break;
            }
        } else if (strcmp(word, "w") == 0 && fscanf(file, "%x %x", &a, &b) == 2) {
            if (depth > 0) {
                Add(&call->expected, a, b);
            } else {
                /* Another library: LIBCD sets the volume of the CD. */
                outside++;
                if (a == SPU_CONTROL) {
                    control = b & ~0x30u;
                    sIs.control = control;
                }
            }
        } else if (strcmp(word, "frame") != 0 || fscanf(file, "%x", &a) != 1) {
            break;
        }
    }
    if (!feof(file)) {
        printf("ERROR: line %d of the record is not correct.\n", sLine);
        sErrors++;
    }
    fclose(file);
    printf("sound: %d calls, %d of them ticks. %d writes are equal, and %d writes are from other libraries. "
           "%d ticks were in a call. %d errors.\n",
           calls, ticks, sWriteCount, outside, sSplits, sErrors);
    return ticks == 0 || sErrors != 0;
}

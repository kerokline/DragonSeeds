/*
 * The test of the sound functions with no audio device (sound_no_device.c).
 *
 *   sound-test state        Check the results and the state with VAB headers
 *                           that this test makes. It uses no game data.
 *   sound-test stop CASE    Do something that must stop the program.
 *   sound-test record FILE  Do the calls of a record from the emulator
 *                           (tools/native/sound_record.lua), and compare each
 *                           result and each header.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "interrupts.h"
#include "platform.h"
#include "sound_log.h"

int Psx_EnterCriticalSection(void);
void Psx_SsInit(void);
void Psx_SsSetTableSize(void *table, int sequences, int parts);
short Psx_SsVabOpenHead(unsigned char *head, int vab);
short Psx_SsVabTransBody(unsigned char *body, int vab);
short Psx_SsVabTransCompleted(int wait);
void Psx_SsVabClose(int vab);
short Psx_SsSeqOpen(unsigned char *data, int vab);
void Psx_SsSeqClose(int sequence);
void Psx_SsSeqPlay(int sequence, int mode, int count);

/* The largest VAB header: 128 programs, all with tones, and 256 body sizes. */
#define HEAD_SIZE (0x20 + 128 * 0x10 + 128 * 0x200 + 0x200)

static int sErrors;
static unsigned char sHead[HEAD_SIZE];
static unsigned char sBody[16];
static FILE *sLog;

static void Expect(const char *name, unsigned int is, unsigned int expected)
{
    if (is != expected) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, is, expected);
        sErrors++;
    }
}

static unsigned int Get16(size_t at) { return sHead[at] | (unsigned int)sHead[at + 1] << 8; }

static void Put16(size_t at, unsigned int value)
{
    sHead[at] = (unsigned char)value;
    sHead[at + 1] = (unsigned char)(value >> 8);
}

/* A header with two used programs (0 and 2) and three bodies. Each size is a
   count of units: 8 bytes from version 5, and 4 bytes before it. */
static void MakeHead(int version, unsigned int size1, unsigned int size2, unsigned int size3)
{
    size_t sizes = 0x20 + (version >= 5 ? 128 : 64) * 0x10 + 2 * 0x200;

    memset(sHead, 0, sizeof(sHead));
    memcpy(sHead, "pBAV", 4);
    sHead[4] = (unsigned char)version;
    Put16(0x12, 2);
    sHead[0x16] = 3;
    sHead[0x20] = 1;
    sHead[0x20 + 2 * 0x10] = 1;
    Put16(sizes + 2, size1);
    Put16(sizes + 4, size2);
    Put16(sizes + 6, size3);
}

static int Load(int vab)
{
    int slot = Psx_SsVabOpenHead(sHead, vab);

    Expect("the result of SsVabTransBody", (unsigned int)Psx_SsVabTransBody(sBody, slot), (unsigned int)slot);
    Expect("the result of SsVabTransCompleted", (unsigned int)Psx_SsVabTransCompleted(1), 1);
    return slot;
}

/* The end of body 0 is the start of the VAB, because body 0 has no bytes. */
static unsigned int Address(void) { return Get16(0x20 + 0xC) << 3; }

static int CheckState(void)
{
    static unsigned char sequence[16] = { 'p', 'Q', 'E', 'S', 0, 0, 0, 1 };

    Psx_EnterCriticalSection();
    Psx_SsInit();
    Expect("the interrupts after SsInit", (unsigned int)Interrupt_CanOccur(), 1);
    Psx_SsSetTableSize(NULL, 1, 1);

    /* The values that the library writes to the header. */
    MakeHead(7, 0x10, 0x20, 0x30);
    Expect("the first VAB", (unsigned int)Load(3), 3);
    Expect("the address of the first VAB", Address(), 0x1010);
    Expect("the end of body 1", Get16(0x20 + 0xE) << 3, 0x1010 + 0x80);
    Expect("the end of body 2", Get16(0x30 + 0xC) << 3, 0x1010 + 0x180);
    Expect("the end of body 3", Get16(0x30 + 0xE) << 3, 0x1010 + 0x300);
    Expect("the index of program 0", Get16(0x20 + 8), 0);
    Expect("the index of program 1", Get16(0x30 + 8), 1);
    Expect("the index of program 2", Get16(0x40 + 8), 1);
    Expect("the index of program 3", Get16(0x50 + 8), 2);
    Expect("a slot that is not free", (unsigned int)Psx_SsVabOpenHead(sHead, 3), (unsigned int)-1);

    /* The memory: the first place with room. */
    MakeHead(7, 0x100, 0, 0);
    Expect("the second VAB", (unsigned int)Load(-1), 0);
    Expect("the address of the second VAB", Address(), 0x1310);
    MakeHead(4, 0x101, 0, 0); /* 0x404 bytes: the block has 0x408 */
    Expect("the third VAB", (unsigned int)Load(1), 1);
    Expect("the address of the third VAB", Address(), 0x1B10);
    Psx_SsVabClose(3);
    Psx_SsVabClose(0);
    MakeHead(7, 0x162, 0, 0); /* 8 bytes too large for the two free blocks */
    Load(2);
    Expect("the address after the third VAB", Address(), 0x1F18);
    MakeHead(7, 0x160, 0, 0); /* it fits exactly */
    Load(0);
    Expect("the address in the two free blocks", Address(), 0x1010);
    MakeHead(7, 0xFFFF, 0, 0);
    Expect("a VAB that is too large", (unsigned int)Psx_SsVabOpenHead(sHead, 5), (unsigned int)-1);

    /* The errors. After each one, the slot is free and no transfer waits. */
    MakeHead(7, 1, 0, 0);
    sHead[1] = 'x';
    Expect("a wrong header", (unsigned int)Psx_SsVabOpenHead(sHead, 5), (unsigned int)-1);
    MakeHead(4, 1, 0, 0);
    Put16(0x12, 65);
    Expect("too many programs", (unsigned int)Psx_SsVabOpenHead(sHead, 5), (unsigned int)-1);
    MakeHead(7, 1, 0, 0);
    Expect("the slot 16", (unsigned int)Psx_SsVabOpenHead(sHead, 16), (unsigned int)-1);
    Expect("a VAB after the errors", (unsigned int)Psx_SsVabOpenHead(sHead, 5), 5);
    Expect("a VAB in a transfer", (unsigned int)Psx_SsVabOpenHead(sHead, 6), (unsigned int)-1);
    Expect("the body of another VAB", (unsigned int)Psx_SsVabTransBody(sBody, 6), (unsigned int)-1);
    Psx_SsVabClose(5); /* the body is not there, so this does nothing */
    Expect("the body after the close", (unsigned int)Psx_SsVabTransBody(sBody, 5), 5);

    /* The sequences. The table has one. */
    Expect("the first sequence", (unsigned int)Psx_SsSeqOpen(sequence, 3), 0);
    Expect("the second sequence", (unsigned int)Psx_SsSeqOpen(sequence, 3), (unsigned int)-1);
    Psx_SsSeqClose(0);
    sequence[0] = 0;
    Expect("data that is not a sequence", (unsigned int)Psx_SsSeqOpen(sequence, 3), 0);
    Psx_SsSeqClose(0);
    sequence[0] = 'p';
    sequence[7] = 2;
    Expect("a wrong version", (unsigned int)Psx_SsSeqOpen(sequence, 3), (unsigned int)-1);
    sequence[7] = 1;
    Expect("the sequence after a wrong version", (unsigned int)Psx_SsSeqOpen(sequence, 3), (unsigned int)-1);
    Psx_SsSeqClose(0);
    Expect("the sequence after a close", (unsigned int)Psx_SsSeqOpen(sequence, 3), 0);

    if (sErrors == 0) {
        printf("The state of the sound functions is correct.\n");
    }
    return sErrors != 0;
}

static int CheckStop(const char *name)
{
    static unsigned char sequence[16] = { 'p', 'Q', 'E', 'S', 0, 0, 0, 1 };

    Psx_SsInit();
    if (strcmp(name, "no-table") == 0) {
        Psx_SsSeqOpen(sequence, 0);
    } else if (strcmp(name, "wrong-sequence") == 0) {
        Psx_SsSetTableSize(NULL, 1, 1);
        Psx_SsSeqPlay(-1, 1, 0);
    }
    printf("ERROR: the program did not stop in the case %s.\n", name);
    return 1;
}

/* Read COUNT bytes of hex from the file into sHead or into OUT. */
static void ReadBytes(FILE *file, unsigned char *out, unsigned int count)
{
    unsigned int i, value;

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%2x", &value) != 1) {
            printf("ERROR: the record ends in a header.\n");
            exit(1);
        }
        out[i] = (unsigned char)value;
    }
}

static int CheckRecord(const char *path)
{
    static unsigned char after[HEAD_SIZE];
    static unsigned char start[16];
    FILE *file = fopen(path, "r");
    char name[32];
    int argument, result, calls = 0, heads = 0;

    if (file == NULL) {
        printf("ERROR: the program cannot open %s.\n", path);
        return 1;
    }
    Psx_SsInit();
    Psx_SsSetTableSize(NULL, 1, 1);
    while (fscanf(file, "%31s %d %d", name, &argument, &result) == 3) {
        int is = result;

        if (strcmp(name, "SsVabOpenHead") == 0) {
            unsigned int count, i;

            if (fscanf(file, "%x", &count) != 1 || count > HEAD_SIZE) {
                printf("ERROR: a header in the record is too large.\n");
                return 1;
            }
            ReadBytes(file, sHead, count);
            ReadBytes(file, after, count);
            is = Psx_SsVabOpenHead(sHead, argument);
            for (i = 0; i < count; i++) {
                if (sHead[i] != after[i]) {
                    printf("ERROR: call %d: the byte 0x%X of the header is not that of the record.\n", calls, i);
                    sErrors++;
                    break;
                }
            }
            heads++;
        } else if (strcmp(name, "SsVabTransBody") == 0) {
            is = Psx_SsVabTransBody(sBody, argument);
        } else if (strcmp(name, "SsVabTransCompleted") == 0) {
            is = Psx_SsVabTransCompleted(argument);
        } else if (strcmp(name, "SsSeqOpen") == 0) {
            ReadBytes(file, start, 8);
            is = Psx_SsSeqOpen(start, argument);
        } else if (strcmp(name, "SsVabClose") == 0) {
            Psx_SsVabClose(argument);
        } else if (strcmp(name, "SsSeqClose") == 0) {
            Psx_SsSeqClose(argument);
        } else {
            printf("ERROR: the record has the function %s.\n", name);
            sErrors++;
        }
        if (is != result) {
            printf("ERROR: call %d: %s(%d) gives %d. The record has %d.\n", calls, name, argument, is, result);
            sErrors++;
        }
        calls++;
    }
    if (!feof(file)) {
        printf("ERROR: the record is not correct after call %d.\n", calls);
        sErrors++;
    }
    fclose(file);
    printf("sound: %d calls, %d headers, %d errors.\n", calls, heads, sErrors);
    return heads == 0 || sErrors != 0;
}

int main(int argc, char **argv)
{
    sLog = tmpfile();
    Sound_SetLog(sLog);
    if (argc == 2 && strcmp(argv[1], "state") == 0) {
        return CheckState();
    }
    if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        return CheckStop(argv[2]);
    }
    if (argc == 3 && strcmp(argv[1], "record") == 0) {
        return CheckRecord(argv[2]);
    }
    fputs("Use one of these commands:\n"
          "    sound-test state\n"
          "    sound-test stop CASE\n"
          "    sound-test record FILE\n", stderr);
    return 2;
}

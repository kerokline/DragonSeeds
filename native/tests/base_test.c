/*
 * The test of the Base part of the platform layer: the critical section, the
 * interrupts, the frame clock and rand. It uses no game data.
 *
 *   base-test clock        Check the interrupts and the frame clock.
 *   base-test stop CASE    Do something that must stop the program.
 *   base-test rand FILE    Compare rand with a record from the emulator
 *                          (tools/native/rand_record.lua).
 *
 * The expected values of VSync come from a run of the US disc in the emulator.
 */
#include <stdio.h>
#include <string.h>

#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"
#include "test_disc.h"

int Psx_EnterCriticalSection(void);
void Psx_ExitCriticalSection(void);
void *Psx_ResetCallback(void);
InterruptHandler Psx_DMACallback(int channel, InterruptHandler handler);
int Psx_VSync(int mode);
int Psx_rand(void);

static int sErrors;
static char sEvents[256];

static void Expect(const char *name, int is, int expected)
{
    if (is != expected) {
        printf("ERROR: %s is %d. It must be %d.\n", name, is, expected);
        sErrors++;
    }
}

static void ExpectEvents(const char *name, const char *expected)
{
    if (strcmp(sEvents, expected) != 0) {
        printf("ERROR: the events of \"%s\" are \"%s\". They must be \"%s\".\n", name, sEvents, expected);
        sErrors++;
    }
    sEvents[0] = '\0';
}

/* Add a name and the count of the vertical blanks to the list of events. */
static void Event(const char *name)
{
    size_t length = strlen(sEvents);

    snprintf(sEvents + length, sizeof(sEvents) - length, "%s%d ", name, Psx_VSync(-1));
}

static void Host(void) { Event("host"); }
static void Pads(void) { Event("pads"); }
static void Slot0(void) { Event("slot0:"); }
static void Slot4(void) { Event("slot4:"); }
static void Slot7(void) { Event("slot7:"); }
static void Dma1(void) { Event("dma1:"); }
static void Dma3(void) { Event("dma3:"); }

/* It ends a transfer in the handler of another transfer. */
static void Dma1Then3(void)
{
    Event("start");
    Interrupt_EndDma(DMA_CD);
    Event("end");
}

/* LIBSND puts its own handler before the handler of the library in this way. */
static InterruptHandler sOldVBlank;

static void NewVBlank(void)
{
    Event("new");
    sOldVBlank();
}

/* VSync(MODE) when GONE vertical blanks came after the last VSync that waited.
   The game measured: the count at its end is EXPECTED after the last one. */
static void CheckWait(int mode, int gone, int expected)
{
    int last, lines, i;

    Psx_VSync(0);
    last = Psx_VSync(-1);
    for (i = 0; i < gone; i++) {
        Clock_Step();
    }
    lines = (gone * CLOCK_LINES_IN_FRAME) & 0xFFFF;
    Expect("the result of VSync(1)", Psx_VSync(1), lines);
    Expect("the result of VSync", Psx_VSync(mode), lines);
    Expect("the count after VSync", Psx_VSync(-1) - last, expected);
    Expect("the result of VSync(1) after a wait", Psx_VSync(1), 0);
}

static int sSoundFrames, sFastSteps;

static void SoundFrame(void)
{
    sSoundFrames++;
}

static void CountFast(void)
{
    sFastSteps += Clock_IsFastStep();
}

/* COUNT steps: the vertical blanks must be COUNT, with SOUNDS frames of sound and FAST short steps. Slot 4 has its callback. */
static void CheckSteps(const char *name, int count, int sounds, int fast)
{
    int start = Psx_VSync(-1), calls = 0, i;
    const char *event;

    sSoundFrames = sFastSteps = 0;
    sEvents[0] = '\0';
    for (i = 0; i < count; i++) {
        Clock_Step();
    }
    for (event = sEvents; (event = strstr(event, "slot4")) != NULL; event++) {
        calls++;
    }
    sEvents[0] = '\0';
    Expect(name, Psx_VSync(-1) - start, count);
    Expect("the frames of sound", sSoundFrames, sounds);
    Expect("the calls of slot 4", calls, sounds);
    Expect("the short steps", sFastSteps, fast);
}

/* The game goes on at each step, and the sound at each second one. */
static void CheckDoubleSpeed(void)
{
    Clock_SetSoundFrame(SoundFrame);
    Clock_SetHostFrame(CountFast);
    CheckSteps("the normal speed", 6, 6, 0);
    Clock_SetDouble(1);
    CheckSteps("the double speed", 6, 3, 6);
    Clock_HoldSpeed(1);
    CheckSteps("the double speed while a movie plays", 6, 6, 0);
    Clock_HoldSpeed(0);
    CheckSteps("the double speed again", 6, 3, 6);
    /* The interrupts are off at three steps, and only the second one has sound. Its callback then runs one time later. */
    Psx_EnterCriticalSection();
    Clock_Step();
    Clock_Step();
    Clock_Step();
    Expect("the callback waits", strstr(sEvents, "slot4") == NULL, 1);
    Psx_ExitCriticalSection();
    Expect("the callback that waited", strstr(sEvents, "slot4") != NULL, 1);
    Clock_SetDouble(0);
    CheckSteps("the normal speed again", 6, 6, 0);
    Clock_SetSoundFrame(NULL);
    Clock_SetHostFrame(NULL);
}

static int CheckClock(void)
{
    unsigned int steps;
    int count;

    Expect("the first EnterCriticalSection", Psx_EnterCriticalSection(), 0);
    Clock_Step(); /* the interrupts are off, and ResetCallback clears this one */
    Expect("the first ResetCallback", Psx_ResetCallback() != NULL, 1);
    Expect("the count after ResetCallback", Psx_VSync(-1), 0);
    Expect("the interrupts after ResetCallback", Interrupt_CanOccur(), 1);
    Clock_Step();
    Expect("the second ResetCallback", Psx_ResetCallback() == NULL, 1);
    Expect("the count after the second ResetCallback", Psx_VSync(-1), 1);

    /* The first six are cases of the US run. */
    CheckWait(2, 0, 2);
    CheckWait(2, 20, 21);
    CheckWait(2, 97, 98);
    CheckWait(2, 314, 315);
    CheckWait(3, 7, 8);
    CheckWait(3, 334, 335);
    CheckWait(0, 0, 1);
    CheckWait(0, 5, 6);
    CheckWait(2, 1, 2);
    CheckWait(3, 0, 3);
    CheckWait(3, 2, 3);

    /* The order in one step. */
    count = Psx_VSync(-1);
    steps = Clock_StepCount();
    Expect("the count before the order check", count > 0, 1);
    sEvents[0] = '\0';
    Clock_SetHostFrame(Host);
    Interrupt_SetBiosVBlankHandler(Pads);
    Clock_SetCallback(7, Slot7);
    Clock_SetCallback(0, Slot0);
    Clock_SetCallback(4, Slot4);
    Psx_VSync(0);
    {
        char expected[128];

        snprintf(expected, sizeof(expected), "host%d pads%d slot0:%d slot4:%d slot7:%d ",
                 count, count, count + 1, count + 1, count + 1);
        ExpectEvents("one step", expected);
    }
    Expect("the steps", (int)(Clock_StepCount() - steps), 1);
    Clock_SetHostFrame(NULL);
    Interrupt_SetBiosVBlankHandler(NULL);
    Clock_SetCallback(0, NULL);
    Clock_SetCallback(7, NULL);

    /* A new handler of the line, which calls the old one. */
    count = Psx_VSync(-1);
    sOldVBlank = Interrupt_SetHandler(INTERRUPT_VBLANK, NewVBlank);
    Expect("the old handler", sOldVBlank != NULL, 1);
    Clock_Step();
    {
        char expected[128];

        snprintf(expected, sizeof(expected), "new%d slot4:%d ", count, count + 1);
        ExpectEvents("a new handler", expected);
    }
    Interrupt_SetHandler(INTERRUPT_VBLANK, sOldVBlank);

    /* The critical section: one interrupt of a line waits, not two. */
    count = Psx_VSync(-1);
    Expect("EnterCriticalSection with the interrupts on", Psx_EnterCriticalSection(), 1);
    Expect("EnterCriticalSection with the interrupts off", Psx_EnterCriticalSection(), 0);
    Clock_Step();
    Clock_Step();
    ExpectEvents("the critical section", "");
    Expect("the count in the critical section", Psx_VSync(-1), count);
    Psx_ExitCriticalSection();
    Expect("the count after the critical section", Psx_VSync(-1), count + 1);
    sEvents[0] = '\0';
    CheckDoubleSpeed();
    Clock_SetCallback(4, NULL);

    /* The DMA callbacks. */
    count = Psx_VSync(-1);
    Interrupt_EndDma(DMA_CD);
    ExpectEvents("a channel with no handler", "");
    Expect("the first DMACallback", Psx_DMACallback(DMA_CD, Dma3) == NULL, 1);
    Expect("the second DMACallback", Psx_DMACallback(DMA_CD, Dma3) == Dma3, 1);
    ExpectEvents("a transfer that ended before", "");
    Psx_DMACallback(DMA_MDEC_OUT, Dma1);
    Psx_EnterCriticalSection();
    Interrupt_EndDma(DMA_CD);
    Interrupt_EndDma(DMA_MDEC_OUT);
    ExpectEvents("a transfer in the critical section", "");
    Psx_ExitCriticalSection();
    {
        char expected[128];

        snprintf(expected, sizeof(expected), "dma1:%d dma3:%d ", count, count);
        ExpectEvents("two transfers", expected);
        Psx_DMACallback(DMA_MDEC_OUT, Dma1Then3);
        Interrupt_EndDma(DMA_MDEC_OUT);
        snprintf(expected, sizeof(expected), "start%d end%d dma3:%d ", count, count, count);
        ExpectEvents("a transfer that ends in a handler", expected);
    }

    if (sErrors == 0) {
        printf("The interrupts and the frame clock are correct.\n");
    }
    return sErrors != 0;
}

static void WaitInHandler(void) { Psx_VSync(0); }
static void ExitInHandler(void) { Psx_ExitCriticalSection(); }

static int CheckStop(const char *name)
{
    if (strcmp(name, "before-reset") == 0) {
        Psx_VSync(0);
    } else if (strcmp(name, "interrupts-off") == 0) {
        Psx_ResetCallback();
        Psx_EnterCriticalSection();
        Psx_VSync(0);
    } else if (strcmp(name, "in-handler") == 0) {
        Psx_ResetCallback();
        Clock_SetCallback(0, WaitInHandler);
        Clock_Step();
    } else if (strcmp(name, "exit-in-handler") == 0) {
        Psx_ResetCallback();
        Clock_SetCallback(0, ExitInHandler);
        Clock_Step();
    }
    printf("ERROR: the program did not stop in the case %s.\n", name);
    return 1;
}

static int CheckRand(const char *path)
{
    FILE *file = fopen(path, "r");
    char line[256];
    int calls = 0, results = 0;

    if (file == NULL) {
        printf("ERROR: the program cannot open %s.\n", path);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        unsigned int before, value = 0, after, is;
        char result[16];

        if (line[0] == '#') {
            continue;
        }
        if (sscanf(line, "%x %15s %x", &before, result, &after) != 3 ||
            (strcmp(result, "-") != 0 && sscanf(result, "%x", &value) != 1)) {
            printf("ERROR: this line of the record is not correct: %s", line);
            fclose(file);
            return 1;
        }
        /* The state is not set from the record. It starts at 0, as on the PS1. */
        if (gRandState != before) {
            printf("ERROR: call %d: the state is %08x. The record has %08x.\n", calls, gRandState, before);
            sErrors++;
            gRandState = before;
        }
        is = (unsigned int)Psx_rand();
        if (strcmp(result, "-") == 0) {
            value = is; /* the record has the states of this call, and no result */
        } else {
            results++;
        }
        if (is != value || gRandState != after) {
            printf("ERROR: call %d: the result is %04x and the state is %08x. The record has %04x and %08x.\n",
                   calls, is, gRandState, value, after);
            sErrors++;
        }
        calls++;
    }
    fclose(file);
    printf("rand: %d calls, %d with a result, %d errors.\n", calls, results, sErrors);
    return results == 0 || sErrors != 0;
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 2 && strcmp(argv[1], "clock") == 0) {
        return CheckClock();
    }
    if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        return CheckStop(argv[2]);
    }
    if (argc == 3 && strcmp(argv[1], "rand") == 0) {
        return CheckRand(argv[2]);
    }
    fputs("Use one of these commands:\n"
          "    base-test us|jp clock\n"
          "    base-test us|jp stop CASE\n"
          "    base-test us|jp rand FILE\n", stderr);
    return 2;
}

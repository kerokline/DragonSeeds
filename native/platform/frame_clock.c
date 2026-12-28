/*
 * The frame clock, and the function VSync of LIBETC.
 *
 * The behavior of VSync and of the callbacks was read from the library code of
 * the US exe, LIBETC VSYNC and INTR_VB. The JP code of VSYNC is the same. The
 * JP code of INTR_VB starts the line counter at the first vertical blank, and
 * the US code starts it at once. VSync gives a difference of two counts, so the
 * start has no effect here.
 */
#include <stddef.h>

#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"

int Psx_VSync(int mode);

static unsigned int sSteps;
static ClockCallback sHostFrame;
static ClockCallback sSoundFrame;
static int sIsDouble;   /* the player wants the double speed */
static int sHoldsSpeed;
static int sIsFastStep;
static int sIsSilentStep; /* the second one of two fast steps: no sound */
static int sSoundWaits;   /* a step had sound, and the callbacks did not run yet */
static int sHasSound;     /* the sound goes on in the callbacks of now */
static int sStarted;
static ClockCallback sCallbacks[CLOCK_CALLBACK_COUNT];

/* The counts of the library. The line counter of the PS1 has 16 bits. */
static unsigned int sVBlanks;
static unsigned int sLines;
static unsigned int sLastVBlanks; /* at the end of the last VSync that waited */
static unsigned int sLastLines;

static void VBlankHandler(void)
{
    int slot;

    sVBlanks++;
    sHasSound = sSoundWaits;
    sSoundWaits = 0;
    for (slot = 0; slot < CLOCK_CALLBACK_COUNT; slot++) {
        if (sCallbacks[slot] != NULL && (slot != CLOCK_SOUND_SLOT || sHasSound)) {
            sCallbacks[slot]();
        }
    }
}

void Clock_Start(void)
{
    int slot;

    sStarted = 1;
    sVBlanks = 0;
    for (slot = 0; slot < CLOCK_CALLBACK_COUNT; slot++) {
        sCallbacks[slot] = NULL;
    }
    Interrupt_SetHandler(INTERRUPT_VBLANK, VBlankHandler);
}

void Clock_SetHostFrame(ClockCallback function)
{
    sHostFrame = function;
}

void Clock_SetSoundFrame(ClockCallback function)
{
    sSoundFrame = function;
}

void Clock_SetCallback(int slot, ClockCallback callback)
{
    if (slot < 0 || slot >= CLOCK_CALLBACK_COUNT) {
        Platform_Stop("The VBlank callback %d is not correct.", slot);
    }
    if (!sStarted) {
        /* The PS1 calls a null function pointer here. */
        Platform_Stop("The program set a VBlank callback before ResetCallback.");
    }
    sCallbacks[slot] = callback;
}

unsigned int Clock_StepCount(void)
{
    return sSteps;
}

void Clock_SetDouble(int isDouble)
{
    sIsDouble = isDouble;
}

int Clock_IsDouble(void)
{
    return sIsDouble;
}

void Clock_HoldSpeed(int holds)
{
    sHoldsSpeed = holds;
}

int Clock_IsFastStep(void)
{
    return sIsFastStep;
}

int Clock_HasSound(void)
{
    return sHasSound;
}

void Clock_Step(void)
{
    sSteps++;
    sIsFastStep = sIsDouble && !sHoldsSpeed;
    sIsSilentStep = sIsFastStep && !sIsSilentStep;
    if (!sIsSilentStep) {
        sSoundWaits = 1;
        if (sSoundFrame != NULL) {
            sSoundFrame();
        }
    }
    if (sHostFrame != NULL) {
        sHostFrame();
    }
    sLines += CLOCK_LINES_IN_FRAME;
    Interrupt_Raise(INTERRUPT_VBLANK);
}

/* Wait until the count of the vertical blanks is TARGET or more. */
static void WaitForVBlank(unsigned int target)
{
    while ((int)(sVBlanks - target) < 0) {
        unsigned int before = sVBlanks;

        /* The PS1 waits for a limited time then, and prints an error. */
        if (!Interrupt_CanOccur()) {
            Platform_Stop("The game called VSync while the interrupts were off. "
                          "The frame that it waits for cannot come.");
        }
        Clock_Step();
        if (sVBlanks == before) {
            Platform_Stop("The game called VSync, but the count of the frames did not go up. "
                          "The handler of the vertical blank is not correct.");
        }
    }
}

/*
 * MODE less than 0: do not wait. The result is the count of the vertical blanks.
 * MODE 1:           do not wait. The result is the count of the lines, below.
 * MODE 0:           wait for the next vertical blank.
 * MODE 2 or more:   wait until MODE vertical blanks after the end of the last
 *                   VSync that waited. If they are in the past, wait for the
 *                   next one.
 *
 * The result of 0, 1, 2 and more is the count of the lines from the last VSync
 * that waited to the start of this call. The code of the game takes no time
 * here, so this count goes up only if a library function made a step.
 *
 * With an interlaced picture, the library also waits for the other field. The
 * field changes at each vertical blank, so that wait is always complete.
 */
int Psx_VSync(int mode)
{
    int lines = (int)((sLines - sLastLines) & 0xFFFF);

    if (mode < 0) {
        return (int)sVBlanks;
    }
    if (mode == 1) {
        return lines;
    }
    WaitForVBlank(mode > 0 ? sLastVBlanks + (unsigned int)mode - 1 : sLastVBlanks);
    WaitForVBlank(sVBlanks + 1);
    sLastVBlanks = sVBlanks;
    sLastLines = sLines;
    return lines;
}

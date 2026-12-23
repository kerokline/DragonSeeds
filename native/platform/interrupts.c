/*
 * The critical section of LIBAPI and the interrupt callbacks of LIBETC.
 *
 * The behavior here was read from the library code of the US exe: LIBAPI A36
 * and A37, and LIBETC INTR and INTR_DMA. The JP code of these objects is the
 * same. A run of the US disc in the emulator gave the values that a comment
 * calls "measured".
 */
#include <stddef.h>

#include "frame_clock.h"
#include "interrupts.h"
#include "platform.h"

int Psx_EnterCriticalSection(void);
void Psx_ExitCriticalSection(void);
void *Psx_ResetCallback(void);
InterruptHandler Psx_DMACallback(int channel, InterruptHandler handler);

/* The interrupts are off when the game starts (measured: the first
   EnterCriticalSection gives 0). */
static int sOn;
static int sStarted;       /* ResetCallback was called */
static int sInHandler;
static unsigned int sWaiting;   /* one bit for each line: the interrupt status */
static InterruptHandler sHandlers[INTERRUPT_LINE_COUNT];
static InterruptHandler sBiosVBlankHandler;
static unsigned int sDmaEnded;  /* one bit for each channel */
static InterruptHandler sDmaHandlers[DMA_CHANNEL_COUNT];

int Interrupt_CanOccur(void)
{
    return sStarted && sOn && !sInHandler;
}

/* The lines that wait and that are on. A line is on when it has a handler. */
static unsigned int ReadyLines(void)
{
    unsigned int ready = 0;
    int line;

    for (line = 0; line < INTERRUPT_LINE_COUNT; line++) {
        if ((sWaiting >> line & 1) && sHandlers[line] != NULL) {
            ready |= 1u << line;
        }
    }
    return ready;
}

/* Run the handlers of all lines that wait. A handler can raise a line, and that
   line runs in the next turn. */
static void RunHandlers(void)
{
    unsigned int ready;
    int line;

    if (!Interrupt_CanOccur()) {
        return;
    }
    ready = ReadyLines();
    if (ready == 0) {
        return;
    }
    sInHandler = 1;
    if ((ready >> INTERRUPT_VBLANK & 1) && sBiosVBlankHandler != NULL) {
        sBiosVBlankHandler();
    }
    while (ready != 0) {
        for (line = 0; line < INTERRUPT_LINE_COUNT; line++) {
            if (ready >> line & 1) {
                sWaiting &= ~(1u << line);
                /* A handler before this one can remove it. */
                if (sHandlers[line] != NULL) {
                    sHandlers[line]();
                }
            }
        }
        ready = ReadyLines();
    }
    sInHandler = 0;
}

static void CheckLine(int line)
{
    if (line < 0 || line >= INTERRUPT_LINE_COUNT) {
        Platform_Stop("The interrupt line %d is not correct.", line);
    }
}

static void CheckChannel(int channel)
{
    if (channel < 0 || channel >= DMA_CHANNEL_COUNT) {
        Platform_Stop("The DMA channel %d is not correct.", channel);
    }
}

InterruptHandler Interrupt_SetHandler(int line, InterruptHandler handler)
{
    InterruptHandler before;

    CheckLine(line);
    before = sHandlers[line];
    /* Before ResetCallback, the library function changes nothing. */
    if (sStarted) {
        sHandlers[line] = handler;
        /* On the PS1, an interrupt that waits occurs when its line goes on. */
        RunHandlers();
    }
    return before;
}

void Interrupt_SetBiosVBlankHandler(InterruptHandler handler)
{
    sBiosVBlankHandler = handler;
}

void Interrupt_Raise(int line)
{
    CheckLine(line);
    sWaiting |= 1u << line;
    RunHandlers();
}

/* The handler of the DMA line: it runs the handler of each channel that ended. */
static void DmaHandler(void)
{
    int channel;

    while (sDmaEnded != 0) {
        for (channel = 0; channel < DMA_CHANNEL_COUNT; channel++) {
            if (sDmaEnded >> channel & 1) {
                sDmaEnded &= ~(1u << channel);
                if (sDmaHandlers[channel] != NULL) {
                    sDmaHandlers[channel]();
                }
            }
        }
    }
}

InterruptHandler Interrupt_SetDmaHandler(int channel, InterruptHandler handler)
{
    InterruptHandler before;

    CheckChannel(channel);
    if (!sStarted) {
        /* The PS1 calls a null function pointer here. */
        Platform_Stop("The program set a DMA handler before ResetCallback.");
    }
    before = sDmaHandlers[channel];
    sDmaHandlers[channel] = handler;
    return before;
}

void Interrupt_EndDma(int channel)
{
    CheckChannel(channel);
    /* A channel with no handler has its interrupt off. */
    if (sDmaHandlers[channel] != NULL) {
        sDmaEnded |= 1u << channel;
        Interrupt_Raise(INTERRUPT_DMA);
    }
}

/* No game function changes the critical section in an interrupt handler. What
   the PS1 does then was not measured, so this stops. */
static void StopInHandler(const char *name)
{
    if (sInHandler) {
        Platform_Stop("An interrupt handler called %s. "
                      "The native build does not permit this.", name);
    }
}

/* The result is 1 if the interrupts were on, and 0 if they were off (measured). */
int Psx_EnterCriticalSection(void)
{
    int before = sOn;

    StopInHandler("EnterCriticalSection");
    sOn = 0;
    return before;
}

/* The interrupts that wait occur before this function returns (measured). */
void Psx_ExitCriticalSection(void)
{
    StopInHandler("ExitCriticalSection");
    sOn = 1;
    RunHandlers();
}

/*
 * The first call starts the interrupts. It also turns them on, so it ends the
 * critical section that the game started before it (measured). Its result is the
 * address of the state of the library. Each later call does nothing, and gives
 * null (measured).
 */
void *Psx_ResetCallback(void)
{
    int i;

    if (sStarted) {
        return NULL;
    }
    sWaiting = 0;
    sDmaEnded = 0;
    for (i = 0; i < INTERRUPT_LINE_COUNT; i++) {
        sHandlers[i] = NULL;
    }
    for (i = 0; i < DMA_CHANNEL_COUNT; i++) {
        sDmaHandlers[i] = NULL;
    }
    sStarted = 1;
    Clock_Start();
    Interrupt_SetHandler(INTERRUPT_DMA, DmaHandler);
    Psx_ExitCriticalSection();
    return &sStarted;
}

InterruptHandler Psx_DMACallback(int channel, InterruptHandler handler)
{
    return Interrupt_SetDmaHandler(channel, handler);
}

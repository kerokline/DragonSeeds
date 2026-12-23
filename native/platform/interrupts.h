#ifndef INTERRUPTS_H
#define INTERRUPTS_H
/*
 * The interrupts of the PS1, for the parts of the platform layer.
 *
 * The program has one thread, and nothing stops it between two lines of C. An
 * interrupt occurs only when a part of the platform layer calls
 * Interrupt_Raise or Interrupt_EndDma. The handler runs in that call. If the
 * interrupts are off, or if a handler runs, the interrupt waits. So the order
 * of the handlers is the same in each run.
 *
 * ResetCallback of LIBETC starts this part (interrupts.c).
 */

typedef void (*InterruptHandler)(void);

/* The lines of the interrupt controller. The number is the bit of the line in
   the two registers, and it gives the order of the handlers. */
enum {
    INTERRUPT_VBLANK = 0,
    INTERRUPT_GPU = 1,
    INTERRUPT_CD = 2,
    INTERRUPT_DMA = 3,
    INTERRUPT_TIMER0 = 4,
    INTERRUPT_TIMER1 = 5,
    INTERRUPT_TIMER2 = 6,
    INTERRUPT_PAD = 7,
    INTERRUPT_SIO = 8,
    INTERRUPT_SPU = 9,
    INTERRUPT_LIGHTPEN = 10,
    INTERRUPT_LINE_COUNT = 11
};

/* The DMA channels. */
enum {
    DMA_MDEC_IN = 0,
    DMA_MDEC_OUT = 1,
    DMA_GPU = 2,
    DMA_CD = 3,
    DMA_SPU = 4,
    DMA_PIO = 5,
    DMA_OT_CLEAR = 6,
    DMA_CHANNEL_COUNT = 7
};

/* The function InterruptCallback of LIBETC: set the handler of one line. Null
   turns the line off. The result is the handler before. */
InterruptHandler Interrupt_SetHandler(int line, InterruptHandler handler);

/* The function DMACallback of LIBETC: set the handler for the end of a transfer
   on one channel. Null turns it off. The result is the handler before. */
InterruptHandler Interrupt_SetDmaHandler(int channel, InterruptHandler handler);

/* The hardware raises one line. */
void Interrupt_Raise(int line);

/* A transfer on one DMA channel ends. This raises INTERRUPT_DMA if the channel
   has a handler. */
void Interrupt_EndDma(int channel);

/*
 * A handler of the BIOS for the vertical blank. The BIOS runs its own handlers
 * before the handlers of the library. LIBPAD reads the pads in one of these, so
 * the game sees the new pads in each VBlank callback. Null removes it.
 */
void Interrupt_SetBiosVBlankHandler(InterruptHandler handler);

/* 1 if an interrupt can occur now: ResetCallback was called, the interrupts are
   on, and no handler runs. */
int Interrupt_CanOccur(void);

#endif

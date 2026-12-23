#ifndef FRAME_CLOCK_H
#define FRAME_CLOCK_H
/*
 * The frame clock: the only time in the program.
 *
 * One step is one vertical blank of an NTSC PS1 (about 1/60 second there). The
 * code of the game takes no time. Time goes on only in Clock_Step, and VSync
 * calls Clock_Step until the frame that the game waits for. The clock never
 * reads the time of the host, so the time of the host changes no result.
 *
 * A window and a run with no window use the same clock. The window part gives a
 * function with Clock_SetHostFrame. It shows the picture and waits for the time
 * of the host. With no such function, a step ends at once.
 */

typedef void (*ClockCallback)(void);

/* The number of callbacks for one vertical blank. The library uses slot 0 for
   LIBDS, slot 4 for LIBSND and slot 7 for LIBMCRD (measured, US). */
#define CLOCK_CALLBACK_COUNT 8

/* The lines of one frame, in steps of the horizontal blank (measured, US). */
#define CLOCK_LINES_IN_FRAME 263

/*
 * One frame goes by. The order is:
 *
 *   1. the host function: the picture of the frame that ends
 *   2. the BIOS handler: the pads (Interrupt_SetBiosVBlankHandler)
 *   3. the count of the vertical blanks goes up
 *   4. the callbacks, slot 0 to slot 7
 *
 * If the interrupts are off, 2 to 4 wait until they are on. A library function
 * that must wait for the hardware (the CD, a movie) also calls this function.
 */
void Clock_Step(void);

/* The number of steps from the start of the program. A file with recorded input
   uses this number. */
unsigned int Clock_StepCount(void);

/* Set the function that shows a frame in the window. It must not change an
   object of the game or raise an interrupt. Null removes it. */
void Clock_SetHostFrame(ClockCallback function);

/* The function VSyncCallbacks of LIBETC: set one callback. Null removes it. */
void Clock_SetCallback(int slot, ClockCallback callback);

/* ResetCallback calls this function one time. */
void Clock_Start(void);

#endif

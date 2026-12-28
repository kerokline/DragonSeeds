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
#define CLOCK_SOUND_SLOT 4

/* The PS1 shows 59.826 frames in one second (psx-spx, NTSC with 263 lines). The CD drive and
   the sound chip use this number. PCSX-Redux gives 2.507 sectors for each frame at double
   speed, and this rate gives the same. */
#define CLOCK_FRAMES_IN_1000_SECONDS 59826

/* The lines of one frame, in steps of the horizontal blank (measured, US). */
#define CLOCK_LINES_IN_FRAME 263

/*
 * One frame goes by. The order is:
 *
 *   1. the sound chip: the samples of the frame that ends
 *   2. the host function: the picture of the frame that ends
 *   3. the BIOS handler: the pads (Interrupt_SetBiosVBlankHandler)
 *   4. the count of the vertical blanks goes up
 *   5. the callbacks, slot 0 to slot 7
 *
 * If the interrupts are off, 3 to 5 wait until they are on. A library function
 * that must wait for the hardware (the CD, a movie) also calls this function.
 *
 * At double speed, the host shows two frames in the time of one (docs/double-speed.md). The sound
 * keeps its speed: 1 and the callback CLOCK_SOUND_SLOT do not run in each second step.
 */
void Clock_Step(void);

/* Turn the double speed on or off, from the next step. It is off at the start. */
void Clock_SetDouble(int isDouble);
int Clock_IsDouble(void);

/* With HOLDS, the steps have the normal speed, also if the double speed is on. libcd.c uses it for a movie:
   its pictures and its sound are in one stream. */
void Clock_HoldSpeed(int holds);

/* 1 if this step has half of the usual time. The host function reads it. */
int Clock_IsFastStep(void);

/* For the callbacks: 1 if the sound also goes on in this vertical blank. */
int Clock_HasSound(void);

/* The number of steps from the start of the program. A file with recorded input
   uses this number. */
unsigned int Clock_StepCount(void);

/* Set the function that shows a frame in the window. It must not change an
   object of the game or raise an interrupt. Null removes it. */
void Clock_SetHostFrame(ClockCallback function);

/* Set the function that runs the sound chip for one frame (sound.c). Null removes it. */
void Clock_SetSoundFrame(ClockCallback function);

/* The function VSyncCallbacks of LIBETC: set one callback. Null removes it. */
void Clock_SetCallback(int slot, ClockCallback callback);

/* ResetCallback calls this function one time. */
void Clock_Start(void);

#endif

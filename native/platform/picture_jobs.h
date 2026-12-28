#ifndef PICTURE_JOBS_H
#define PICTURE_JOBS_H
/*
 * The work of the renderer: the pictures between the last two records (docs/frame-rate.md, "The record and the
 * renderer"). The renderer can have its own thread. Then the game never waits for it. If the renderer is late, it
 * goes on with the newest records, and the pictures between the older ones do not come.
 *
 * Only the thread of the game calls these functions.
 */
#include "display.h"
#include "frame_record.h"

#define JOB_PICTURES_MAX 2

/* Call it one time, before all others. With no thread, Jobs_Draw draws the pictures itself. SCALE is the largest scale of a
   record (frame_record.h). DRAWER draws the fine pictures (gpu.h). It can be null. */
void Jobs_Start(int hasThread, int scale, const GpuFineDrawer *drawer);

/* Write a line to the file PATH for each picture: its record, its part of the way, its size and its times. */
void Jobs_SetLog(const char *path);

/* An empty record. The caller has it until Jobs_Release. The renderer can have it longer. */
FrameRecord *Jobs_NewRecord(void);
void Jobs_Release(FrameRecord *record);

/* The screen goes to the next picture of the game. The pictures between two others are old now. The whole picture of the
   last step is not: the screen shows it from now on, also if the renderer completes it later. */
void Jobs_NextStep(void);

/* Draw COUNT pictures between two records, with the same distance from one to the next. With HAS_WHOLE, also draw the
   picture NOW itself, for the next step. Call it at most one time in a step. */
void Jobs_Draw(const FrameRecord *before, const FrameRecord *now, int count, int hasWhole);

/* The number of pictures that are ready. After Jobs_Wait, they are all ready. A cut of the camera has none. */
int Jobs_ReadyCount(void);
void Jobs_Wait(void);

/* A picture that is ready. It stays until the next Jobs_NextStep. */
const DisplayPicture *Jobs_Picture(int number);

/* The whole picture that the last step made, or null if there is none, or if it is not ready. It does not wait. */
const DisplayPicture *Jobs_WholePicture(void);

#endif

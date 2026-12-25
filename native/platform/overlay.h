#ifndef OVERLAY_H
#define OVERLAY_H
/*
 * The load of an overlay, a file JOB/NAME.X of the disc (docs/modes.md, "The loaders").
 */

/* Prepare the loads. Call it one time, after Data_SetFolder, Version_Select and Disc_Open, before the
   game starts. */
void Overlay_Start(void);

/* The overlay that is in memory now: "sm", for example. Null before the first load, and
   during a load. */
const char *Overlay_Current(void);

#endif

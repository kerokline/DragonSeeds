#ifndef OVERLAY_H
#define OVERLAY_H
/*
 * The load of an overlay, a file JOB/NAME.X of the disc (docs/modes.md, "The loaders").
 */
#include "disc_image.h"

/* Prepare the loads. Call it one time, after Data_SetFolder, Version_Select and Disc_Open, before the
   game starts. */
void Overlay_Start(void);

/* Find the file of an overlay: "dm" is JOB/DM.X. The result is 0 if the disc does not have it. */
int Overlay_FindFile(const char *image, DiscFile *file);

/* The overlay that is in memory now: "sm", for example. Null before the first load, and
   during a load. */
const char *Overlay_Current(void);

/* A function that gets each new result of Overlay_Current. Null removes it. */
void Overlay_SetListener(void (*listener)(const char *image));

#endif

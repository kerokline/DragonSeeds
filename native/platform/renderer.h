#ifndef RENDERER_H
#define RENDERER_H
/*
 * The renderer: it draws a picture at any moment between two pictures of a battle or a scene, from their two records
 * (frame_record.h, and docs/frame-rate.md, "The record and the renderer").
 *
 * It has its own GPU, GTE, LIBGS and arena (render_names.h). It uses no object of the game, and a picture depends
 * only on the two records. So it can run on another thread (picture_jobs.h). Only one thread can use it at a time.
 */
#include "display.h"
#include "frame_record.h"

/*
 * Draw the picture at PART of the way from BEFORE to NOW: 0 is the first one, and 1 is the second one. The
 * result is 0, with no picture, if there is a cut of the camera between the two.
 */
int Renderer_Draw(const FrameRecord *before, const FrameRecord *now, double part, DisplayPicture *picture);

/* The picture is a fine one if NOW is a scene (gpu.h). A scene has a picture also if BEFORE is not good, or if there is
   a cut: all parts are then at their place in NOW. RUNNER runs the bands of a fine picture (Gpu_SetRunner). */
void Renderer_SetRunner(GpuRunner runner);

/* Platform_Stop of the renderer (picture_jobs.c). */
void Renderer_Stop(const char *format, ...) PLATFORM_FORMAT(1, 2) PLATFORM_NORETURN;

#endif

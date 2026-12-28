#ifndef SMOOTH_BATTLE_H
#define SMOOTH_BATTLE_H
/*
 * The smooth battles: one more picture between two pictures of the game (docs/frame-rate.md,
 * "The smooth battles"). include/smooth.h has the marks in the game C.
 *
 * The game draws the picture N, and it shows the picture N - 1 for two vertical blanks at that time.
 * So the place of all parts in N is known before the second vertical blank, and the picture between
 * the two comes with no more delay. It has the fighters, the effects, the camera, the arena, the bars
 * and the flash halfway between N - 1 and N. Its numbers are those of N.
 *
 * In an evade, the game shows each picture for three vertical blanks. Then two pictures come, at one third
 * and at two thirds. The game does not clear the picture there: it makes the old one darker and draws on it.
 * A picture between two others starts from the same old picture as N, so the trails stay as they are.
 *
 * A scene with SMOOTH_SCENE has fine pictures (Gpu_StartFine), because its parts move by a pixel or less in one step.
 * The player can also select fine pictures for all of this (the resolution in settings.h).
 * The renderer draws such a picture for the first vertical blank too, in place of the one of the game.
 *
 * The game does not see this: smooth_battle.c only copies its objects to a record (frame_record.h), and the
 * renderer draws from the records with a library and a GPU of its own (renderer.h).
 */
#include "display.h"

/* Make the pictures. With no call, the program makes none. Call it before the game starts. With HAS_THREAD, the
   renderer has its own thread, and the game does not wait for it (picture_jobs.h). With HAS_BETWEEN, it draws the
   pictures between two others. With a SCALE of more than 1, the pictures of the battles and the scenes above have SCALE
   pixels for each pixel of the PS1, in the two directions, also without HAS_BETWEEN. DRAWER draws them (gpu.h), or it is
   null. */
void Smooth_Start(int hasThread, int hasBetween, int scale, const GpuFineDrawer *drawer);

/* For the log of the parts (sort_log.c): the mark of the packet that the library makes now. */
typedef enum { SMOOTH_MARK_NONE, SMOOTH_MARK_PART, SMOOTH_MARK_PANEL } SmoothMark;
SmoothMark Smooth_NextMark(void);
/* 1 if the picture that the game draws now has a record: a battle, or a scene with SMOOTH_SCENE. */
int Smooth_HasRecord(void);

/* The scale of a scene is at least this with HAS_BETWEEN. Its parts move by less than a pixel of the PS1. */
#define SMOOTH_SCENE_SCALE 4

/* A vertical blank comes. Call it before the window shows its picture. */
void Smooth_NextFrame(void);

/* The picture for this vertical blank in place of the one of the game, or null. It does not wait. If the renderer is
   late, the result has the number of the last picture and no pixels, so the window shows that one again. After some
   vertical blanks, it is null. */
const DisplayPicture *Smooth_Picture(void);

/* The last pictures that the program made, if they are for the picture that the screen shows now. NUMBER is 0,
   or 1 for the second one of an evade. Null if there is none. It waits for the renderer. */
const DisplayPicture *Smooth_LastPicture(int number);

/* The fine picture of what the screen shows now, in place of the one of the game. Null if there is none. It waits too. */
const DisplayPicture *Smooth_WholePicture(void);

#endif

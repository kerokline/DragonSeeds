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
 * The game does not see this: smooth_battle.c puts back each object of the game, the GTE and the GPU.
 */
#include "display.h"

/* Make the pictures. With no call, the program makes none. Call it before the game starts. */
void Smooth_Start(void);

/* A vertical blank comes. Call it before the window shows its picture. */
void Smooth_NextFrame(void);

/* The picture for this vertical blank in place of the one of the game, or null. */
const DisplayPicture *Smooth_Picture(void);

/* The last pictures that the program made, if they are for the picture that the screen shows now. NUMBER is 0,
   or 1 for the second one of an evade. Null if there is none. */
const DisplayPicture *Smooth_LastPicture(int number);

#endif

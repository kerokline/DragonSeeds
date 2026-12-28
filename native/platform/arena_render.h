#ifndef ARENA_RENDER_H
#define ARENA_RENDER_H
/*
 * The arena of the renderer (renderer.h). arena_render.c is compiled one time for each disc.
 */
#include "frame_record.h"
#include "smooth.h"

typedef struct {
    /* Give the objects the values of a record. TABLES has the ordering tables of the renderer. */
    void (*load)(const ArenaObjects *in, int buffer, const GsOT *const tables[ARENA_TABLE_COUNT]);
    /* The functions that draw a part, with the numbers ARENA_CLIP_FLOOR and ARENA_DRAW. */
    void (*draw[ARENA_CALL_COUNT])(void);
    /* The numbers that move the arena. */
    SmoothArena moves;
} ArenaRenderer;

extern const ArenaRenderer render_us_gArenaRenderer, render_jp_gArenaRenderer;

#endif

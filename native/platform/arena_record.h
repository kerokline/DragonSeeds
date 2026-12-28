#ifndef ARENA_RECORD_H
#define ARENA_RECORD_H
/*
 * The arena in the record of a picture (frame_record.h). This is the side of the game. arena_record.c is
 * compiled one time for each disc, with the names of that game.
 */
#include "frame_record.h"

typedef struct {
    /* Copy the objects that the functions of the arena read. TABLES gets the ordering tables that they use. */
    void (*copy)(ArenaObjects *out, int buffer, const GsOT *tables[ARENA_TABLE_COUNT]);
    /* The number of a function that draws a part of the arena, or -1. */
    int (*number)(void (*draw)(void));
} ArenaRecorder;

extern const ArenaRecorder gArenaRecorder_us, gArenaRecorder_jp;

#endif

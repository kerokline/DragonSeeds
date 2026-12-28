/*
 * The arena of the renderer (arena_render.h).
 *
 * The functions that draw the arena are the matching C of the game: src/job/vs/800C0264.c, 800C276C.c and
 * 800C4318.c. The build compiles them one more time for the renderer, with the names of render_arena_names.h.
 * This file has the objects that they use then. So the renderer draws the arena with the code of the game, and
 * with no object of the game. If that code uses an object that is not here, the link fails.
 */
#include <stddef.h>

#include "vs.h"
#include "arena_render.h"

void Battle_ClipFloorToHorizon(void);
void Battle_DrawArena(void);
void Coord_SetRotation(SVECTOR *rotation, GsCOORDINATE2 *system);
MATRIX *RotMatrixZYX(SVECTOR *rotation, MATRIX *matrix);

s32 gBattleState[30];
ViewLine gCamLine;
GsCOORDINATE2 gArenaFloorCoord;
SVECTOR gArenaFloorRot;
SVECTOR gModelRots[6];
s32 gArenaId;
s32 gBattlePhase;
s32 gBattleFlags;
u8 gArenaTopStripUs[2][4];
u16 gScreenBufferTops[2][2];
u16 gOt2Point;
GsOT gOt0[2];
GsOT gOt2[2];
GsOT gOt3[2];
POLY_GT4 gArenaFloorPrims[2][441];
POLY_FT4 gArenaBackPrims[2][5];
POLY_FT4 gArenaNearPrims[2][10];

/* The functions write to these before they read them. */
SVECTOR gArenaVert;
DVECTOR gArenaPoints[22][22];
s32 gArenaDepthCues[22][22];
Rect gClipRect;
ClipArea gHorizonClipPrims[2];
ClipArea gScreenClipPrims[2];

static GsCOORDINATE2 sGround;

/* As in src/main/80017F34.c. */
void Coord_SetRotation(SVECTOR *rotation, GsCOORDINATE2 *system)
{
    MATRIX matrix;
    int i;

    for (i = 0; i < 3; i++) {
        matrix.t[i] = system->coord.t[i];
    }
    RotMatrixZYX(rotation, &matrix);
    system->coord = matrix;
    system->flg = 0;
}

/* The name memcpy is that of the PsyQ library here. */
#define COPY(to, from) __builtin_memcpy(&(to), &(from), sizeof(to))

static void Load(const ArenaObjects *in, int buffer, const GsOT *const tables[ARENA_TABLE_COUNT])
{
    COPY(gBattleState, in->battleState);
    COPY(gCamLine, in->camLine);
    sGround = in->ground;
    sGround.super = NULL;
    sGround.sub = &gArenaFloorCoord;
    gArenaFloorCoord = in->floor;
    gArenaFloorCoord.super = &sGround;
    gArenaFloorCoord.sub = NULL;
    gArenaFloorRot = in->floorRot;
    gModelRots[3] = in->stripRot;
    gArenaId = in->arena;
    gBattlePhase = in->phase;
    gBattleFlags = in->flags;
    COPY(gArenaTopStripUs, in->topStripUs);
    gScreenBufferTops[buffer][0] = in->bufferTop;
    gOt2Point = in->ot2Point;
    COPY(gArenaFloorPrims[buffer], in->floorPrims);
    COPY(gArenaBackPrims[buffer], in->backPrims);
    COPY(gArenaNearPrims[buffer], in->nearPrims);
    gOt0[buffer] = *tables[ARENA_TABLE_0];
    gOt2[buffer] = *tables[ARENA_TABLE_2];
    gOt3[buffer] = *tables[ARENA_TABLE_3];
}

const ArenaRenderer gArenaRenderer = {
    Load,
    { Battle_ClipFloorToHorizon, Battle_DrawArena },
    { &gBattleState[5], &gBattleState[10], { &gBattleState[11], &gBattleState[13] }, { &gCamLine.unkC, &gCamLine.unk14 },
      &sGround }
};

/*
 * The arena in the record of a picture: the side of the game (arena_record.h).
 *
 * The build gives this file the names of JOB/VS.X, so the objects here are those of the game. arena_render.c
 * is the other side, and it has the same objects one more time.
 */
#include "vs.h"
#include "arena_record.h"

void Battle_ClipFloorToHorizon(void);
void Battle_DrawArena(void);

#ifdef VERSION_JP
#define RECORDER gArenaRecorder_jp
#else
#define RECORDER gArenaRecorder_us
#endif

/* The name memcpy is that of the PsyQ library here. */
#define COPY(to, from)                                                       \
    do {                                                                     \
        typedef char SameSize[sizeof(to) == sizeof(from) ? 1 : -1];          \
        (void)sizeof(SameSize);                                              \
        __builtin_memcpy(&(to), &(from), sizeof(to));                        \
    } while (0)

static void Copy(ArenaObjects *out, int buffer, const GsOT *tables[ARENA_TABLE_COUNT])
{
    COPY(out->battleState, gBattleState);
    COPY(out->camLine, gCamLine);
    out->ground = gModelCoords[3];
    out->floor = gArenaFloorCoord;
    out->floorRot = gArenaFloorRot;
    out->stripRot = gModelRots[3];
    out->arena = gArenaId;
    out->phase = gBattlePhase;
    out->flags = gBattleFlags;
    COPY(out->topStripUs, gArenaTopStripUs);
    out->bufferTop = gScreenBufferTops[buffer][0];
    out->ot2Point = gOt2Point;
    COPY(out->floorPrims, gArenaFloorPrims[buffer]);
    COPY(out->backPrims, gArenaBackPrims[buffer]);
    COPY(out->nearPrims, gArenaNearPrims[buffer]);
    tables[ARENA_TABLE_0] = &gOt0[buffer];
    tables[ARENA_TABLE_2] = &gOt2[buffer];
    tables[ARENA_TABLE_3] = &gOt3[buffer];
}

static int Number(void (*draw)(void))
{
    return draw == Battle_ClipFloorToHorizon ? ARENA_CLIP_FLOOR : draw == Battle_DrawArena ? ARENA_DRAW : -1;
}

const ArenaRecorder RECORDER = { Copy, Number };

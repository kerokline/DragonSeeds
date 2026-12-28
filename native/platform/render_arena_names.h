#ifndef RENDER_ARENA_NAMES_H
#define RENDER_ARENA_NAMES_H
/*
 * The names of the arena of the renderer (arena_render.c). The build gives this header to that file and to the
 * three files of the game C that draw the arena, one time for each disc.
 *
 * A name of the game that is not here keeps its name, and no object of the program has it: the names of the
 * game have the prefix of a disc. So the link fails if this code uses one more object of the game.
 */
#include "psyq_api.h"
#include "render_names.h"

#ifdef VERSION_JP
#define RENDER_DISC(name) render_jp_##name
#else
#define RENDER_DISC(name) render_us_##name
#endif

#define Battle_ClipFloorToHorizon RENDER_DISC(Battle_ClipFloorToHorizon)
#define Battle_DrawArena RENDER_DISC(Battle_DrawArena)
#define Battle_DrawArenaStrip RENDER_DISC(Battle_DrawArenaStrip)
#define Coord_SetRotation RENDER_DISC(Coord_SetRotation)
#define gArenaBackPrims RENDER_DISC(gArenaBackPrims)
#define gArenaDepthCues RENDER_DISC(gArenaDepthCues)
#define gArenaFloorCoord RENDER_DISC(gArenaFloorCoord)
#define gArenaFloorPrims RENDER_DISC(gArenaFloorPrims)
#define gArenaFloorRot RENDER_DISC(gArenaFloorRot)
#define gArenaId RENDER_DISC(gArenaId)
#define gArenaNearPrims RENDER_DISC(gArenaNearPrims)
#define gArenaPoints RENDER_DISC(gArenaPoints)
#define gArenaRenderer RENDER_DISC(gArenaRenderer)
#define gArenaTopStripUs RENDER_DISC(gArenaTopStripUs)
#define gArenaVert RENDER_DISC(gArenaVert)
#define gBattleFlags RENDER_DISC(gBattleFlags)
#define gBattlePhase RENDER_DISC(gBattlePhase)
#define gBattleState RENDER_DISC(gBattleState)
#define gCamLine RENDER_DISC(gCamLine)
#define gClipRect RENDER_DISC(gClipRect)
#define gHorizonClipPrims RENDER_DISC(gHorizonClipPrims)
#define gModelRots RENDER_DISC(gModelRots)
#define gOt0 RENDER_DISC(gOt0)
#define gOt2 RENDER_DISC(gOt2)
#define gOt2Point RENDER_DISC(gOt2Point)
#define gOt3 RENDER_DISC(gOt3)
#define gScreenBufferTops RENDER_DISC(gScreenBufferTops)
#define gScreenClipPrims RENDER_DISC(gScreenClipPrims)

#endif

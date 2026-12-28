#ifndef GS_STATE_H
#define GS_STATE_H
/*
 * The state of LIBGS that its functions share. The game C reads some objects of
 * LIBGS directly, and psyq.h declares those. The comment of each object gives its
 * address on the US disc.
 */
#include "psyq.h"

/* The packet of GsSortClear: it clears one frame buffer. */
typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} ClearPacket;

typedef struct {
    s16 packetX[2], packetY[2]; /* 0x80097268, 0x8009726C: the offset of the packets */
    s16 origin[2];              /* 0x80097270: the center of the picture */
    s16 position[2];            /* 0x800972EC: the drawing offset of the GTE */
    RECT clip;                  /* 0x800972F0: the clip area in a frame buffer */
    u32 frameCount;             /* 0x800972F8: it is never 0 */
    s16 offsetInGpu;            /* 0x800972FE: not 0 if the GPU adds the drawing offset */
    ClearPacket clear[2];
    s32 width, height;          /* 0x80097380, 0x80097384 */
    s32 lightMode;              /* 0x8009738C */
    s32 sortShift;              /* 0x80097390: GsInit3D sets 10 */
    s32 sortLimit;              /* 0x80097388: GsInit3D sets 0x3FFF */
    MATRIX lightDirection;      /* 0x80097398: one row for each light */
    MATRIX lightColor;          /* 0x800973B8: one column for each light */
    MATRIX screen;              /* 0x800973E8: from the world to the screen */
    MATRIX identity;            /* 0x80097408 */
    MATRIX view;                /* 0x80097428: the same as SCREEN after GsSetRefView2 */
    MATRIX aspect;              /* 0x80097448: the shape of a pixel */
} GsState;

extern GsState gGs;

/* Move the lines, boxes, polygons, sprites and models that come next by COLUMNS (wide.h). 0 is the PS1. */
void Gs_MoveDrawing(int columns);

/* A function that runs at the end of each GsSwapDispBuff. Null removes it. */
void Gs_SetSwapListener(void (*listener)(void));

/* Functions that run before and after each GsDrawOt (smooth_battle.c). Null removes them. */
void Gs_SetDrawListeners(void (*before)(void), void (*after)(const GsOT *table));

/* A function that runs before each GsSortObject4 (smooth_battle.c). Null removes it. */
void Gs_SetObjectListener(void (*listener)(const GsDOBJ2 *object, GsOT *table, int shift));

/* A line, a box, a polygon or a sprite that the game draws. */
typedef struct {
    char kind;          /* S and F: GsSortSprite and GsSortFastSprite. B: GsSortBoxFill. G: GsSortPoly. L: GsSortLine */
    const void *object; /* the argument of the game */
    const void *caller; /* the place in the code after the call */
    int x, y, w, h;     /* on the screen. For G, W and H are to the last corner */
    unsigned int texture; /* its place in the VRAM, or 0 */
    unsigned int color;   /* blue, green and red. For G, the color of the first corner */
} GsSortedPart;

/* A function that gets each part that is not hidden (sort_log.c). Null removes it. */
void Gs_SetSortListener(void (*listener)(const GsSortedPart *part));

/* A function that the library calls before it makes the packet of each part that is not hidden (smooth_battle.c). */
void Gs_SetPacketListener(void (*listener)(void));

/* The primitives of each GsSortObject4 get their depth from the matrix DEPTH, and their places on the
   screen from SCREEN, which is the matrix of the GTE. Null for DEPTH: both come from the GTE. */
void Gs_SetDepthMatrix(const MATRIX *depth, const MATRIX *screen);

/* OUT = A * B for two systems with a translation. OUT can be A or B. */
void Gs_Combine(const MATRIX *a, const MATRIX *b, MATRIX *out);

/* Make the camera VIEW follow the system SUPER (GsSetRefView2, libgs_3d.c). */
void Gs_FollowSystem(GsCOORDINATE2 *super);

#endif

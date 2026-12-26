#ifndef PSYQ_H
#define PSYQ_H
/*
 * Types and data of the PsyQ library that game code uses.
 *
 * The types follow the names of the PsyQ headers (libgte, libgpu, libgs,
 * libcd). They are written for this project, and they have only what the
 * game uses. The size checks are true for PS1. A type with a pointer is
 * larger on a 64-bit host.
 *
 * The objects at the end belong to the library, not to the game
 * (docs/sdk.md, "Library data that the game code reads"). The platform layer
 * of the native build must supply them.
 */

#include "common.h"
#include "layout.h"

/* ------------------------------------------------------------ libgte */

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
LAYOUT_SIZE(SVECTOR, 8);

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
LAYOUT_SIZE(VECTOR, 0x10);

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
LAYOUT_SIZE(MATRIX, 0x20);

/* ------------------------------------------------------------ libgpu */

typedef struct {
    s16 x, y, w, h;
} RECT;
LAYOUT_SIZE(RECT, 8);

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;
LAYOUT_SIZE(DRAWENV, 0x5C);

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;
LAYOUT_SIZE(DISPENV, 0x14);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;
LAYOUT_SIZE(POLY_G4, 0x24);

/* ------------------------------------------------------------- libcd */

typedef struct {
    u8 val0, val1, val2, val3;
} CdlATV;
LAYOUT_SIZE(CdlATV, 4);

/* ------------------------------------------------------------- libgs */

typedef struct {
    unsigned p : 24;
    unsigned num : 8;
} GsOT_TAG;
LAYOUT_SIZE(GsOT_TAG, 4);

typedef struct {
    u32 length;
    GsOT_TAG *org;
    u32 offset;
    u32 point;
    GsOT_TAG *tag;
} GsOT;
LAYOUT_SIZE_PS1(GsOT, 0x14);

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;
LAYOUT_SIZE(GsSPRITE, 0x24);

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u8 r, g, b;
} GsBOXF;
LAYOUT_SIZE(GsBOXF, 0x10);

typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;
LAYOUT_SIZE_PS1(GsCOORDINATE2, 0x50);

typedef struct {
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;
LAYOUT_SIZE_PS1(GsDOBJ2, 0x10);

typedef struct {
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    GsCOORDINATE2 *super;
} GsRVIEW2;
LAYOUT_SIZE_PS1(GsRVIEW2, 0x20);

/* What GsGetTimInfo finds in a TIM picture. */
typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw, ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u32 *clut;
} GsIMAGE;
LAYOUT_SIZE_PS1(GsIMAGE, 0x1C);

typedef struct {
    s32 vx, vy, vz;
    u8 r, g, b;
} GsF_LIGHT;
LAYOUT_SIZE(GsF_LIGHT, 0x10);

typedef struct {
    s16 dqa;
    s32 dqb;
    u8 rfc, gfc, bfc;
} GsFOGPARAM;
LAYOUT_SIZE(GsFOGPARAM, 0xC);

/* ------------------------------------------------- data of the library */

/* One entry of the table that the RotMatrix functions read. */
typedef struct {
    s16 s, c;
} SinCos;
LAYOUT_SIZE(SinCos, 4);

extern SinCos rcossin_tbl[4096]; /* US 0x8005509C, JP 0x800533F8 */
extern s32 StCdIntrFlag; /* US 0x80094BE4, JP 0x8008F5F8 */
extern s16 PSDBASEX[2]; /* US 0x80097260, JP 0x80060374 */
extern s16 PSDBASEY[2]; /* US 0x80097264, JP 0x80060378 */
extern DRAWENV GsDRAWENV; /* US 0x80097278, JP 0x80093198 */
extern DISPENV GsDISPENV; /* US 0x800972D8, JP 0x80093208 */
extern s16 gActiveBuffer; /* US 0x800972FC, JP 0x8009B958 */
extern u8 *GsOUT_PACKET_P; /* US 0x80097480, JP 0x8008F574 */

#endif

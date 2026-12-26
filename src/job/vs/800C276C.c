#include "vs.h"
#include "gte.h"

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

void Coord_SetRotation(SVECTOR *arg0, GsCOORDINATE2 *arg1);
void GsGetLws(GsCOORDINATE2 *arg0, MATRIX *arg1, MATRIX *arg2);
void GsSetLsMatrix(MATRIX *arg0);
void DpqColor(CVECTOR *arg0, s32 arg1, CVECTOR *arg2);
void GsSortPoly(void *arg0, GsOT *arg1, u16 arg2);
void Battle_DrawArenaStrip(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_FT4 *arg4, s32 arg5, s32 arg6);
void GsInitCoordinate2(GsCOORDINATE2 *arg0, GsCOORDINATE2 *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 rsin(s32 arg0);
s32 rcos(s32 arg0);

/* One row of the projected floor points. On JP the row address must be a value
   of its own before the column is added (US: a plain index). */
#ifdef VERSION_JP
#define ARENA_ROW(n) ({ DVECTOR *row = gArenaPoints[n]; row; })
#else
#define ARENA_ROW(n) gArenaPoints[n]
#endif

/* US 0x800C276C, JP 0x800C0BA8 */
void Battle_DrawArena(void) {
    MATRIX m0;
    MATRIX m1;
    CVECTOR col = { 0x80, 0x80, 0x80, 0 };
    CVECTOR out;
    GsCOORDINATE2 coord;
    s32 w;
    s32 i;
    s32 j;
    s32 c;
    s32 k;
    s32 x;
    s32 s;
    s32 h;
    s32 v;
    /* REFACTOR(weight): retail keeps the strip x offset and the FT4 pointer of
       the last loop in one pseudo (s4 in both). Two plain locals put the offset
       in t1 and move the gActiveBuffer base from s6 to s4 (10 rows). */
    union { s32 n; POLY_FT4 *q; } y;
    POLY_GT4 *p;

    i = gCamLine.unkC;
    x = gCamLine.unk14;
    j = 0x4B0;
    if (i < 0) {
        j = -0x4B0;
    }
    j = (i + j) / 0x960;
    w = (gBattleState[14] & 0xFFFF0000) + j;
    j = 0x4B0;
    gBattleState[14] = w;
    if (x < 0) {
        j = -0x4B0;
    }
    j = (x + j) / 0x960;
    v = (w & 0xFFFF) + (j << 16);
    i = (s16)v * 0x960;
    x = (v >> 16) * 0x960;
    gBattleState[14] = v;
    gArenaFloorCoord.coord.t[0] = i;
    gArenaFloorCoord.coord.t[1] = 0;
    gArenaFloorCoord.coord.t[2] = x;
    Coord_SetRotation(&gArenaFloorRot, &gArenaFloorCoord);
    GsGetLws(&gArenaFloorCoord, &m1, &m0);
    GsSetLsMatrix(&m0);

    c = 0x189C;
    x = -0x189C;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 22; j++, x += 0x258) {
            gArenaVert.vx = x;
            gArenaVert.vy = 0;
            gArenaVert.vz = c;
            gte_ldv0(&gArenaVert);
            gte_rtps();
            gte_stsxy(&gArenaPoints[j][i]);
            gte_stdp(&gArenaDepthCues[j][i]);
        }
        x = -0x189C;
        c -= 0x258;
    }

    c = 0;
    p = gArenaFloorPrims[gActiveBuffer];
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 21; j++) {
            for (i = c; i < 21; p += 2, i += 2) {
                if (ARENA_ROW(j)[i].vx < -0xA0 - WIDE_COLUMNS && ARENA_ROW(j + 1)[i].vx < -0xA0 - WIDE_COLUMNS &&
                    ARENA_ROW(j)[i + 1].vx < -0xA0 - WIDE_COLUMNS && ARENA_ROW(j + 1)[i + 1].vx < -0xA0 - WIDE_COLUMNS) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vy < gBattleState[7] && ARENA_ROW(j + 1)[i].vy < gBattleState[7] &&
                    ARENA_ROW(j)[i + 1].vy < gBattleState[7] && ARENA_ROW(j + 1)[i + 1].vy < gBattleState[7]) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vx > 0xA0 + WIDE_COLUMNS && ARENA_ROW(j + 1)[i].vx > 0xA0 + WIDE_COLUMNS &&
                    ARENA_ROW(j)[i + 1].vx > 0xA0 + WIDE_COLUMNS && ARENA_ROW(j + 1)[i + 1].vx > 0xA0 + WIDE_COLUMNS) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vy > 0x78 && ARENA_ROW(j + 1)[i].vy > 0x78 &&
                    ARENA_ROW(j)[i + 1].vy > 0x78 && ARENA_ROW(j + 1)[i + 1].vy > 0x78) {
                    continue;
                }
                DpqColor(&col, gArenaDepthCues[j][i], &out);
                p->r0 = out.r;
                p->g0 = out.g;
                p->b0 = out.b;
                DpqColor(&col, gArenaDepthCues[j + 1][i], &out);
                p->r1 = out.r;
                p->g1 = out.g;
                p->b1 = out.b;
                DpqColor(&col, gArenaDepthCues[j][i + 1], &out);
                p->r2 = out.r;
                p->g2 = out.g;
                p->b2 = out.b;
                DpqColor(&col, gArenaDepthCues[j + 1][i + 1], &out);
                p->r3 = out.r;
                p->g3 = out.g;
                p->b3 = out.b;
                x = ARENA_ROW(j)[i].vy;
                p->x0 = ARENA_ROW(j)[i].vx;
                p->y0 = x;
                x = ARENA_ROW(j + 1)[i].vy;
                p->x1 = ARENA_ROW(j + 1)[i].vx;
                p->y1 = x;
                x = ARENA_ROW(j)[i + 1].vy;
                p->x2 = ARENA_ROW(j)[i + 1].vx;
                p->y2 = x;
                x = ARENA_ROW(j + 1)[i + 1].vy;
                p->x3 = ARENA_ROW(j + 1)[i + 1].vx;
                p->y3 = x;
                GsSortPoly(p, &gOt2[gActiveBuffer], 0);
            }
            c ^= 1;
        }
        c = 1;
        p = gArenaFloorPrims[gActiveBuffer];
        p++;
    }

    s = rsin(gBattleState[5] - gBattleState[10]);
    gBattleState[10] = gBattleState[5];
    gBattleState[11] += s * 0x3000;
    j = (gBattleState[11] >> 17) & 0x1FF;
    y.n = j - 0x2A0;
    h = gBattleState[7] - 0xEC;
    if (h >= -0x78) {
        h = -0x78;
    }
    x = -0x78 - h;
    Battle_DrawArenaStrip(x, 0xEF, -0x78, 0x78 - x, &gArenaBackPrims[gActiveBuffer][0], c, y.n);
    /* Far from the center, the floor can end a few lines below this strip. The last line
       that the strip shows (0xEE) goes on behind the floor. */
    WIDE_DO(Wide_SortStrip(&gArenaBackPrims[gActiveBuffer][0], y.n, 0x78 - x, 0x78 - x + WIDE_STRIP_MORE, 0xEE, 0xEE,
                           &gOt3[gActiveBuffer], c););
    gModelRots[3].vy &= 0xFFF;
    switch (gArenaId) {
    case 1:
        gBattleState[13] += s * 0x2800;
        j = (gBattleState[13] >> 17) & 0x1FF;
        y.n = j - 0x2A0;
        h = gBattleState[7] - 0x4C;
        if (h >= 0x28) {
            h = 0x28;
        }
        Battle_DrawArenaStrip(0x40, 0x8F, h, h + 0x50, &gArenaNearPrims[gActiveBuffer][0], 0, y.n);
        WIDE_DO(Wide_SortStrip(&gArenaNearPrims[gActiveBuffer][0], y.n, h + 0x50, h + 0x50 + WIDE_STRIP_MORE, 0x8E, 0x8E,
                               &gOt3[gActiveBuffer], 0););
        break;
    case 2:
#ifdef VERSION_JP
        gBattleState[13] += 0x8000;
        gBattleState[13] += s << 13;
#else
        gBattleState[13] += s << 13;
        if ((u8)gBattlePhase != 7 && !(gBattleFlags & 0x100000)) {
            gBattleState[13] += 0x8000;
        }
#endif
        j = (gBattleState[13] >> 17) & 0x1FF;
        GsInitCoordinate2(0, &coord);
        coord.coord.t[0] = ((rcos(gBattleState[5] + 0x800) * 0x7D0) >> 12) + gCamLine.unkC;
        coord.coord.t[1] = 0x104;
        coord.coord.t[2] = ((rsin(gBattleState[5] + 0x800) * 0x7D0) >> 12) + gCamLine.unk14;
        GsGetLs(&coord, &m0);
        y.n = j - 0x2A0;
        if (m0.t[2] != 0) {
            j = m0.t[1] * 500 / m0.t[2];
        } else {
            j = gBattleState[7];
        }
        if (j < -0x78) {
            j = -0x78;
        }
        if (j > 0xA0) {
            j = 0xA0;
        }
        h = j - 0x60;
        Battle_DrawArenaStrip(0x90, gBattleState[7] - h + 0x90, h, gBattleState[7], &gArenaNearPrims[gActiveBuffer][0], 1, y.n);
        if (h > -0x78) {
            i = -0xA0;
            x = j + 0x18;
            y.q = gArenaNearPrims[gActiveBuffer];
            y.q += 4;
            if (x > 0x90) {
                x = 0x90;
            }
            /* The two quads start at column 96 of their picture. */
            WIDE_DO(Wide_SortStrip(y.q, -0x100, h - x, h, -0x70 - x, 0x8F, &gOt3[gActiveBuffer], 1););
            for (j = 0; j < 2; y.q++, j++) {
                y.q->r0 = 0x80;
                y.q->g0 = 0x80;
                y.q->b0 = 0x80;
                y.q->u0 = gArenaTopStripUs[j][0];
                y.q->v0 = -0x70 - x;
                y.q->u1 = gArenaTopStripUs[j][0] - 0x61;
                y.q->v1 = -0x70 - x;
                y.q->u2 = gArenaTopStripUs[j][0];
                y.q->v2 = 0x8F;
                y.q->u3 = gArenaTopStripUs[j][0] - 0x61;
                y.q->v3 = 0x8F;
                y.q->x0 = i;
                y.q->x2 = i;
                y.q->y0 = h - x;
                y.q->y1 = h - x;
                y.q->x1 = i + 0xA0;
                y.q->x3 = i + 0xA0;
                i = 0;
                y.q->y2 = h;
                y.q->y3 = h;
                GsSortPoly(y.q, &gOt3[gActiveBuffer], 1);
            }
        }
    }
}

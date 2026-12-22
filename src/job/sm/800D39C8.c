#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
u16 GetClut(s32 arg0, s32 arg1);
void SetSemiTrans(POLY_FT4 *arg0, s32 arg1);
void SetShadeTex(POLY_FT4 *arg0, s32 arg1);
void SetPolyFT4(POLY_FT4 *arg0);

/* US 0x800D39C8 */
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count) {
    POLY_FT4 p;
    /* Not used. It makes the frame 0x78 bytes, as in the retail code. */
    s32 pad[4];
    s32 i;
    s32 d;
    s16 y;

    for (i = 0; i < count; i++) {
        SetPolyFT4(&p);
        SetSemiTrans(&p, 0);
        SetShadeTex(&p, 1);
        p.r0 = 0x80;
        p.g0 = 0x80;
        p.b0 = 0x80;
        p.u0 = D_8010AE10[row][i * 2];
        p.v0 = D_8010AE10[row][i * 2 + 1];
        p.u1 = D_8010AE10[row][i * 2] + 0x30;
        p.v1 = D_8010AE10[row][i * 2 + 1];
        p.u2 = D_8010AE10[row][i * 2];
        p.v2 = D_8010AE10[row][i * 2 + 1] + 0x10;
        p.u3 = D_8010AE10[row][i * 2] + 0x30;
        p.v3 = D_8010AE10[row][i * 2 + 1] + 0x10;
        p.tpage = 0x1C;
        p.clut = GetClut(0x380, 0x1E4);
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                p.x0 = 0x30;
                y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                p.y0 = y;
                p.x1 = 0x60;
                p.y1 = y;
                p.x2 = 0x30;
                p.y2 = y + (gChoiceFrames - i) * 2;
                p.x3 = 0x60;
                p.y3 = y + (gChoiceFrames - i) * 2;
            } else {
                p.x0 = 0x30;
                p.x1 = 0x60;
                p.x2 = 0x30;
                p.y0 = i * 24 + 0x3C;
                p.y1 = i * 24 + 0x3C;
                p.y2 = i * 24 + 0x3C;
                p.x3 = 0x60;
                p.y3 = i * 24 + 0x3C;
            }
        } else {
            p.x0 = 0x30;
            p.x1 = 0x60;
            p.x2 = 0x30;
            p.y0 = i * 24 + 0x3C;
            p.y1 = i * 24 + 0x3C;
            p.y2 = i * 24 + 0x4C;
            p.x3 = 0x60;
            p.y3 = i * 24 + 0x4C;
        }
        GsSortPoly(&p, &gOt0[D_800972FC], 1);
        p.u0 = 0;
        p.v0 = 0x70;
        p.u1 = 0x40;
        p.v1 = 0x70;
        p.u2 = 0;
        p.v2 = 0x88;
        p.u3 = 0x40;
        p.v3 = 0x88;
        p.tpage = 0x1B;
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                d = (gChoiceFrames - i) * 3;
                y = i * 24 + (s16)((24 - d) / 2 + 0x38);
                p.y0 = y;
                p.y1 = y;
                p.x0 = 0x28;
                p.x1 = 0x68;
                p.x2 = 0x28;
                p.y2 = y + d;
                p.x3 = 0x68;
                p.y3 = y + d;
            } else {
                p.x0 = 0x28;
                p.y0 = i * 24 + 0x38;
                p.x1 = 0x68;
                p.y1 = i * 24 + 0x38;
                p.x2 = 0x28;
                p.y2 = i * 24 + 0x38;
                p.x3 = 0x68;
                p.y3 = i * 24 + 0x38;
            }
        } else {
            p.x0 = 0x28;
            p.y0 = i * 24 + 0x38;
            p.x1 = 0x68;
            p.y1 = i * 24 + 0x38;
            p.x2 = 0x28;
            p.y2 = i * 24 + 0x50;
            p.x3 = 0x68;
            p.y3 = i * 24 + 0x50;
        }
        p.clut = GetClut(0x380, 0x1E9);
        GsSortPoly(&p, &gOt0[D_800972FC], 0);
    }
    for (i = 0; i < count; i++) {
        D_8010DAE0.attribute = 0x40000000;
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                D_8010DAE0.x = 0x2C;
                D_8010DAE0.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                D_8010DAE0.w = 0x38;
                D_8010DAE0.h = (gChoiceFrames - i) * 2;
            } else {
                D_8010DAE0.x = 0x2C;
                D_8010DAE0.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                D_8010DAE0.w = 0x38;
                D_8010DAE0.h = 0;
            }
        } else {
            D_8010DAE0.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
            D_8010DAE0.x = 0x2C;
            D_8010DAE0.w = 0x38;
            D_8010DAE0.h = 0x12;
        }
        if (sel == i && p.y0 == p.y3 - 0x18) {
            D_8010DAE0.r = 0xFF;
        } else {
            D_8010DAE0.r = 0;
        }
        D_8010DAE0.g = 0;
        D_8010DAE0.b = 0;
        GsSortBoxFill(&D_8010DAE0, &gOt2[D_800972FC], 1);
    }
#ifdef VERSION_JP
    if (gChoiceFrames < count + 7) {
#else
    if (gChoiceFrames < count + 7 && gPadPaused == 0) {
#endif
        gChoiceFrames++;
    }
    return p.y3 - p.y0 == 0x18;
}

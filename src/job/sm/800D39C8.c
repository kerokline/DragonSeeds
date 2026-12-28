#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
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

    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_PLACE(2042, 0, gChoiceFrames);
    for (i = 0; i < count; i++) {
        SetPolyFT4(&p);
        SetSemiTrans(&p, 0);
        SetShadeTex(&p, 1);
        p.r0 = 0x80;
        p.g0 = 0x80;
        p.b0 = 0x80;
        p.u0 = gChoiceRects[row][i * 2];
        p.v0 = gChoiceRects[row][i * 2 + 1];
        p.u1 = gChoiceRects[row][i * 2] + 0x30;
        p.v1 = gChoiceRects[row][i * 2 + 1];
        p.u2 = gChoiceRects[row][i * 2];
        p.v2 = gChoiceRects[row][i * 2 + 1] + 0x10;
        p.u3 = gChoiceRects[row][i * 2] + 0x30;
        p.v3 = gChoiceRects[row][i * 2 + 1] + 0x10;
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
        SMOOTH_POLY(i * 2, 0);
        GsSortPoly(&p, &gOt0[gActiveBuffer], 1);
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
        SMOOTH_POLY(i * 2 + 1, 0);
        GsSortPoly(&p, &gOt0[gActiveBuffer], 0);
    }
    for (i = 0; i < count; i++) {
        gPanelBox.attribute = 0x40000000;
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                gPanelBox.x = 0x2C;
                gPanelBox.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                gPanelBox.w = 0x38;
                gPanelBox.h = (gChoiceFrames - i) * 2;
            } else {
                gPanelBox.x = 0x2C;
                gPanelBox.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                gPanelBox.w = 0x38;
                gPanelBox.h = 0;
            }
        } else {
            gPanelBox.y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
            gPanelBox.x = 0x2C;
            gPanelBox.w = 0x38;
            gPanelBox.h = 0x12;
        }
        if (sel == i && p.y0 == p.y3 - 0x18) {
            gPanelBox.r = 0xFF;
        } else {
            gPanelBox.r = 0;
        }
        gPanelBox.g = 0;
        gPanelBox.b = 0;
        SMOOTH_BOX(100 + i, 0);
        GsSortBoxFill(&gPanelBox, &gOt2[gActiveBuffer], 1);
    }
#ifdef VERSION_JP
    if (gChoiceFrames < count + 7) {
#else
    if (gChoiceFrames < count + 7 && gPadPaused == 0) {
#endif
        gChoiceFrames++;
    }
    WIDE_ANCHOR(WIDE_CENTER);
    return p.y3 - p.y0 == 0x18;
}

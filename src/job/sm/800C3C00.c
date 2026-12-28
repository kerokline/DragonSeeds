#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void SetPolyG4(void *arg0);
void SetSemiTrans(void *arg0, s32 arg1);
void SetShadeTex(void *arg0, s32 arg1);

void Shop_DrawFace(Unk24 arg0, Unk24 arg1);

/* US 0x800C3C00 */
void Shop_DrawHost(void) {
    POLY_G4 *p;

    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(1, gSprites[7].x, 0);
    if (gSprites[7].x == 0 && gDlgText != gDlgEmptyLine) {
        Shop_DrawFace(gSprites[8], gSprites[9]);
    }
    if (gSprites[7].x != 0x100) {
        GsSortFastSprite(&gSprites[7], &gOt3[gActiveBuffer], 0);
    }
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
    if (gSprites[7].x == 0) {
        p = &gShopDlgWindow;
        SetPolyG4(p);
        SetSemiTrans(p, 1);
        SetShadeTex(p, 1);
        p->x0 = -0xA0 - WIDE_COLUMNS;
        p->y0 = 0x34;
        p->x1 = 0xA0 + WIDE_COLUMNS;
        p->y1 = 0x34;
        p->x2 = -0xA0 - WIDE_COLUMNS;
        p->y2 = 0x78;
        p->x3 = 0xA0 + WIDE_COLUMNS;
        p->y3 = 0x78;
        p->r0 = 0;
        p->g0 = 0x32;
        p->b0 = 0x96;
        p->r1 = 0;
        p->g1 = 0x32;
        p->b1 = 0x96;
        p->r2 = 0;
        p->g2 = 0;
        p->b2 = 0;
        p->r3 = 0;
        p->g3 = 0;
        p->b3 = 0;
        GsSortPoly(p, &gOt3[gActiveBuffer], 0);
    }
}

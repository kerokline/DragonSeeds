#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D6870 */
void Shop_DrawFace(Unk24 a, Unk24 b) {
    u16 next[6] = {1, 2, 0, 2, 0, 1};
    u16 r;
    GsSPRITE *q;

#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        gFaceFrames++;
    }
    r = Rng_Range(100);
#ifndef VERSION_JP
    if (gPadPaused != 0 && r == 0) {
        r = 1;
    }
#endif
    if (r == 0 || gFaceFrames - gFaceBlinkFrame < 7) {
        GsSortFastSprite(&a, &gOt0[gActiveBuffer], 1);
        if (r == 0) {
            gFaceBlinkFrame = gFaceFrames;
        }
    }
#ifdef VERSION_JP
    if ((gDlgTextDone != 0 || gDlgTextHasMore != 0) && gFaceFrames - gFaceMouthFrame >= 5) {
        gFaceSilent = 1;
    } else if (gDlgTextDone == 0 && gDlgTextHasMore == 0 && gDlgText != gDlgEmptyLine) {
        gFaceSilent = 0;
    }
#else
    if (((gDlgTextDone != 0 || gDlgTextHasMore != 0) && gFaceFrames - gFaceMouthFrame >= 5) ||
        gDlgText == gDlgEmptyLine) {
        gFaceSilent = 1;
    } else if (gDlgTextDone == 0 && gDlgTextHasMore == 0) {
        gFaceSilent = 0;
    }
#endif
    if (gFaceSilent != 0) {
        gFaceMouth = 2;
    } else if (gFaceMouth != 2) {
        q = &gSprites[9];
        q->attribute = 0x01000000;
        q->tpage = 0x19;
        q->cx = 0x2C0;
        q->cy = 0x1F2;
        q->r = q->g = q->b = 0x80;
        q->u = 0;
        q->my = 0;
        q->mx = 0;
        q->scaley = 0x1000;
        q->scalex = 0x1000;
        q->rotate = 0;
        q->v = gFaceMouth * 40 + 0x20;
        GsSortFastSprite(&b, &gOt0[gActiveBuffer], 1);
    }
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        if (gDlgTextDone == 0 && gDlgTextHasMore == 0) {
            if (gFaceFrames - gFaceMouthFrame == 4) {
                if (r < 0x46 - gFaceMouth * 20) {
                    gFaceMouth = next[gFaceMouth * 2];
                } else {
                    gFaceMouth = next[gFaceMouth * 2 + 1];
                }
                goto set;
            }
        } else if (gFaceSilent != 0) {
        set:
            gFaceMouthFrame = gFaceFrames;
        }
    }
}

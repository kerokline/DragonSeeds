#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern u8 gDlgEmptyLine[];
extern void *gDlgText;
extern s32 gDlgTextState[];
extern s32 D_8010DA90;
extern s32 D_8010DA94;
extern s32 D_8010DA98;
extern u16 D_8010DA9C;
extern u16 D_8010DA9E;

/* US 0x800D6870 */
void Shop_DrawFace(Unk24 a, Unk24 b) {
    u16 next[6] = {1, 2, 0, 2, 0, 1};
    u16 r;

#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        D_8010DA90++;
    }
    r = Rng_Range(100);
#ifndef VERSION_JP
    if (gPadPaused != 0 && r == 0) {
        r = 1;
    }
#endif
    if (r == 0 || D_8010DA90 - D_8010DA94 < 7) {
        GsSortFastSprite(&a, &gOt0[D_800972FC], 1);
        if (r == 0) {
            D_8010DA94 = D_8010DA90;
        }
    }
#ifdef VERSION_JP
    if ((gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010DA90 - D_8010DA98 >= 5) {
        D_8010DA9E = 1;
    } else if (gDlgTextState[6] == 0 && gDlgTextState[7] == 0 && gDlgText != gDlgEmptyLine) {
        D_8010DA9E = 0;
    }
#else
    if (((gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010DA90 - D_8010DA98 >= 5) ||
        gDlgText == gDlgEmptyLine) {
        D_8010DA9E = 1;
    } else if (gDlgTextState[6] == 0 && gDlgTextState[7] == 0) {
        D_8010DA9E = 0;
    }
#endif
    if (D_8010DA9E != 0) {
        D_8010DA9C = 2;
    } else if (D_8010DA9C != 2) {
        D_800922B4.attribute = 0x01000000;
        D_800922B4.tpage = 0x19;
        D_800922B4.cx = 0x2C0;
        D_800922B4.cy = 0x1F2;
        D_800922B4.r = D_800922B4.g = D_800922B4.b = 0x80;
        D_800922B4.u = 0;
        D_800922B4.my = 0;
        D_800922B4.mx = 0;
        D_800922B4.scaley = 0x1000;
        D_800922B4.scalex = 0x1000;
        D_800922B4.rotate = 0;
        D_800922B4.v = D_8010DA9C * 40 + 0x20;
        GsSortFastSprite(&b, &gOt0[D_800972FC], 1);
    }
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        if (gDlgTextState[6] == 0 && gDlgTextState[7] == 0) {
            if (D_8010DA90 - D_8010DA98 == 4) {
                if (r < 0x46 - D_8010DA9C * 20) {
                    D_8010DA9C = next[D_8010DA9C * 2];
                } else {
                    D_8010DA9C = next[D_8010DA9C * 2 + 1];
                }
                goto set;
            }
        } else if (D_8010DA9E != 0) {
        set:
            D_8010DA98 = D_8010DA90;
        }
    }
}

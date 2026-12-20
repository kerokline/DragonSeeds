#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 gPadPaused;
extern u8 D_8005AC58[][20];
extern s16 D_800972FC;
extern Unk24 D_800922B4;
extern u8 D_8009FAB8[];
extern void *gDlgText;
extern s32 gDlgTextState[];
extern s32 D_8010DA90;
extern s32 D_8010DA94;
extern s32 D_8010DA98;
extern u16 D_8010DA9C;
extern u16 D_8010DA9E;

/* US 0x800D6870 */
void func_800D6870(Unk24 a, Unk24 b) {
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
        func_80035E30(&a, D_8005AC58[D_800972FC], 1);
        if (r == 0) {
            D_8010DA94 = D_8010DA90;
        }
    }
#ifdef VERSION_JP
    if ((gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010DA90 - D_8010DA98 >= 5) {
        D_8010DA9E = 1;
    } else if (gDlgTextState[6] == 0 && gDlgTextState[7] == 0 && gDlgText != D_8009FAB8) {
        D_8010DA9E = 0;
    }
#else
    if (((gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010DA90 - D_8010DA98 >= 5) ||
        gDlgText == D_8009FAB8) {
        D_8010DA9E = 1;
    } else if (gDlgTextState[6] == 0 && gDlgTextState[7] == 0) {
        D_8010DA9E = 0;
    }
#endif
    if (D_8010DA9E != 0) {
        D_8010DA9C = 2;
    } else if (D_8010DA9C != 2) {
        D_800922B4.unk0 = 0x01000000;
        D_800922B4.unkC = 0x19;
        D_800922B4.unk10 = 0x2C0;
        D_800922B4.unk12 = 0x1F2;
        D_800922B4.unk14 = D_800922B4.unk15 = D_800922B4.unk16 = 0x80;
        D_800922B4.unkE = 0;
        D_800922B4.unk1A = 0;
        D_800922B4.unk18 = 0;
        D_800922B4.unk1E = 0x1000;
        D_800922B4.unk1C = 0x1000;
        D_800922B4.unk20 = 0;
        D_800922B4.unkF = D_8010DA9C * 40 + 0x20;
        func_80035E30(&b, D_8005AC58[D_800972FC], 1);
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

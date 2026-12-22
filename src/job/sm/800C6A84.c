#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 D_800FCFC4[];
extern void *D_800FD8D8[];
extern void *D_800FDD84[];
extern void *D_800FDE38[];
extern u8 D_800FDE48[];
extern u8 D_800FDEE0[];
extern void *D_800FE18C[];
extern u8 gShopSlideStep;
extern u8 gDlgLineDone;
#ifdef VERSION_JP
extern s32 gDlgTextState[];
#endif
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern u8 D_8010D352;
extern u8 D_8010D353;
extern u8 D_8010D354;
extern u8 D_8010D355;
extern u8 D_8010D356;
extern s32 gJunkShopStep;
extern void *gDlgText;

/* US 0x800C6A84 */
void JunkShop_Greet(void) {
    s16 v;
    void **t;
    s32 n;
    void *p;

    if (gJunkShopStep < 0 && gFade.unk6 == 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        D_8010D352 = Rng_Range(2);
        D_8010D353 = 0;
        D_8010D354 = 0;
        D_8010D355 = 0;
        D_8010D356 = 0;
        if (gSave[0].unkC48 >> 15) {
            if (gSave[0].unk320[0].unk0 != 0 &&
                ((gSave[0].unk224 < 40 && gSave[0].unk320[0].unk6F[0].unk0 == 100 &&
                  gSave[0].unk320[0].unk6F[1].unk0 == 78) ||
                 (gSave[0].unk224 < 10 && gSave[0].unk320[0].unk6F[0].unk0 == 100) ||
                 (gSave[0].unk224 < 30 && gSave[0].unk320[0].unk6F[1].unk0 == 78))) {
                if (gSave[0].unk320[0].unk3 == 0 && (u8 *)gSave[0].unk320[0].unk24 != 0) {
#ifdef VERSION_JP
                    gDlgText = D_800FD8D8[Rng_Range(4)];
#else
                    n = 4;
                    t = D_800FD8D8;
                    gDlgText = t[Rng_Range(n)];
#endif
                } else {
                    D_8010D356 = 1;
                    D_8010D352 = 0;
                    gSave[0].unk238 = 0;
                    gDlgText = D_800FDE48;
                    if (gSave[0].unk320[0].unk6F[0].unk0 == 100) {
                        gSave[0].unk320[0].unk6F[0].unk0 = 22;
                    }
                    if (gSave[0].unk320[0].unk6F[1].unk0 == 78) {
                        gSave[0].unk320[0].unk6F[1].unk0 = 0;
                    }
                }
            } else if (gSave[0].unk320[0].unk0 == 0) {
                p = D_800FD8D8[Rng_Range(4)];
                D_8010D352 = 0;
                gSave[0].unk238 = 0;
                gDlgText = p;
            } else if (gSave[0].unk320[0].unk2A[1] == 0 && gSave[0].unk320[0].unk2A[0] != 0 &&
                       (gSave[0].unk320[0].unk5E & 0x40)) {
                if (gSave[0].unk320[0].unk2A[0] == 2) {
                    D_8010D355 = 1;
                    Tim_LoadEntryAt(5, 0x2C0, 0, 0x2C0, 0x1F8);
                }
                gSave[0].unk320[0].unk5E &= 0xBF;
                gDlgText = D_800FE18C[gSave[0].unk320[0].unk2A[0] - 1];
                if (D_8010D352 == 0 && gSave[0].unk238 == 0) {
                    D_8010D353 = 3;
                }
            } else if ((D_8010D352 == 0 && gSave[0].unk238 == 0) ||
                       (gSave[0].unk320[0].unk3 == 0 && (u8 *)gSave[0].unk320[0].unk24 != 0)) {
                gDlgText = D_800FD8D8[Rng_Range(4)];
            } else {
                gDlgText = D_800FDD84[Rng_Range(7)];
            }
        } else {
            gSave[0].unkC48 |= 0x8000;
            D_8010D352 = 0;
            gSave[0].unk238 = 0;
            gDlgText = D_800FCFC4;
            if (gSave[0].unk320[0].unk0 != 0) {
                if (gSave[0].unk320[0].unk3 != 0) {
                    D_8010D353 = 2;
                } else {
                    D_8010D353 = 0;
                }
            } else {
                D_8010D353 = 1;
            }
        }
        gDlgLineDone = 0;
    }
    if (gSprites[7].x > 0) {
        if (gFade.unk6 == 0 && gFade.unk0 == 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            v = Shop_SlideDistance(0, gShopSlideStep);
            gSprites[9].x = v;
            gSprites[8].x = v;
            gSprites[7].x = v;
        }
        if (gSprites[7].x == 0) {
            D_8010D354 = 1;
        }
    } else if (gDlgLineDone != 0 && D_8010D354 != 0) {
        if (D_8010D355 != 0) {
            func_800D6FCC(&gSprites[6], 0x01000000, 11, 0, 0, 0x2C0, 0x1F8);
            gSprites[6].h = 0x90;
            gSprites[6].w = 0x90;
            gSprites[6].x = -0x90;
            gSprites[6].y = -0x68;
            GsSortFastSprite(&gSprites[6], &gOt3[D_800972FC], 1);
        }
#ifdef VERSION_JP
        /* JP has no test of unk323 and unk344 here. It reads gDlgTextDone and
         * gDlgTextHasMore as gDlgTextState[6] and [7], and unk238 as D_80084588. */
        if ((gDlgTextState[6] != 0 &&
             (D_8010D353 != 0 || D_8010D352 != 0 || gSave[0].unk238 != 0 ||
              D_8010D356 != 0)) ||
            gDlgTextState[7] != 0) {
#else
        if ((gDlgTextDone != 0 &&
             !(gSave[0].unk320[0].unk3 == 0 && (u8 *)gSave[0].unk320[0].unk24 != 0) &&
             (D_8010D353 != 0 || D_8010D352 != 0 || gSave[0].unk238 != 0 ||
              D_8010D356 != 0)) ||
            gDlgTextHasMore != 0) {
#endif
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            if (D_8010D353 == 0) {
                D_8010D355 = 0;
                if ((D_8010D352 == 0 && gSave[0].unk238 == 0) ||
                    (gSave[0].unk320[0].unk3 == 0 && (u8 *)gSave[0].unk320[0].unk24 != 0)) {
                    if (D_8010D356 == 0) {
                        gJunkShopStep = 0x80000014;
                    } else {
                        Snd_PlaySe(10);
                        Snd_PlaySe(3);
                        gDlgText = D_800FDEE0;
                        D_8010D356 = 0;
                        gDlgLineDone = 0;
                    }
                } else {
                    Snd_PlaySe(3);
                    gJunkShopStep = 0x80000002;
                }
            } else {
                Snd_PlaySe(3);
                gDlgLineDone = 0;
                gDlgText = D_800FDE38[D_8010D353 - 1];
                D_8010D353 = 0;
            }
        }
    }
}

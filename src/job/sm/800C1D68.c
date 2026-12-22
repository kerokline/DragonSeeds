#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __mulsf3 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035E30(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void WeaponShop_DrawStock(s32 arg0);
void Shop_DrawGearStats(u8 arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Sprite;

#ifdef VERSION_JP
/* The JP save block is shorter (data) */
typedef struct {
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0xF8];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x17];
    /* 0x328 */ u8 unk348;
} Unk84350;

/* JP adds the row before the index (text) */
#define PRICE_ADJ(n) (*(D_800F8920[1] + (n)))
#else
typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0xF8];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x27];
    /* 0x348 */ u8 unk348;
} Unk84350;

#define PRICE_ADJ(n) (D_800F8920[1][(n)])
#endif

extern Unk84350 gSave;
extern u8 D_80084698;
extern s32 gFrameCount;
extern u8 gOt2[][20];
extern u8 gOt3[][20];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 gSprites[];
extern s16 D_800972FC;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];
extern u8 gWeaponShopSale;
extern u8 gShopGearKind;
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[2][3];
extern u8 D_800F9F04[];
extern u8 D_800FA034[];
extern u8 D_800FA4F8[];
extern u8 gShopSlideStep;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern u8 gDlgLineDone;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s16 D_8010D29C;
extern u8 D_8010D29E;
extern Sprite D_8010D2A0;
extern float D_8010D2B0;
extern s16 D_8010D2C8[];
extern s16 D_8010D2D0[];
extern s32 gWeaponShopStep;
extern u8 D_8010D322;
extern u8 D_8010D323;
extern s16 D_8010D32C;
extern u8 D_8010D34C;
extern Sprite D_8010DAB8;
extern void *gDlgText;
extern u8 gShopMenuFrames;
extern Sprite D_8010DB20;
extern s32 gShopFrameCount;

/* US 0x800C1D68 */
void WeaponShop_Buy(void) {
    float have;
    s16 v;
    s16 i;
    s16 ok = 0;
    s32 sel = 0;
    s32 idx;
    s32 tv;
    s32 t;
    Sprite *s;
    Sprite *p;
    Sprite *r;
    Sprite *q;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        D_8010D322 = 0;
        D_8010D32C = 0xEC;
        D_8010D323 = 0;
        D_8010D2A0.unk4 = -0x90;
        D_8010D2A0.unk6 = -0x50;
        D_8010D2A0.unk8 = 0xA0;
        D_8010D2A0.unkA = 0x10;
        switch (D_80084698) {
        case 0:
        case 1:
            D_8010D34C = 0;
            break;
        case 2:
            D_8010D34C = 1;
            break;
        default:
            D_8010D34C = 2;
            break;
        }
        switch (gShopGearKind & 1) {
        case 0:
            Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        case 1:
            Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        }
        D_8010D29C = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        D_8010D2A0.unkE = 0;
        D_8010D2A0.unkD = 0;
        D_8010D2A0.unkC = 0;
        D_8010D29E = 1;
        gShopSlideStep = 0;
        if (gWeaponShopSale != 0) {
            D_8010D2B0 = 0.8f;
        } else {
            D_8010D2B0 = 1.0f;
        }
    }
    if (gSprites[7].unk4 < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        v = Shop_SlideDistance(1, gShopSlideStep);
        gSprites[9].unk4 = v;
        gSprites[8].unk4 = v;
        gSprites[7].unk4 = v;
    } else if (gSprites[7].unk4 == 0x100) {
        if (D_8010D322 < 16) {
            D_8010D322++;
        } else {
            ok = 1;
        }
        if (ok) {
            if (D_8010D29C == 0) {
                D_8010D2A0.unk0 = 0x50000000;
                D_8010D2A0.unk4 = -0x90;
                D_8010D2A0.unk8 = 0xA0;
                D_8010D2A0.unkA = 0x10;
                D_8010D2A0.unk6 = D_8010D323 * 16 - 0x50;
                t = gFrameCount * 8;
                i = t & 0xF8;
                /* REFACTOR(count): three pointers to one record give the
                 * three base copies (v1, a1, a2) that retail uses. */
                s = &D_8010D2A0;
                p = &D_8010D2A0;
                r = &D_8010D2A0;
                if (t & 0x80) {
                    s->unkE = 0x1F - i;
                } else {
                    s->unkE = i + 0x20;
                }
                s->unkC = p->unkD = r->unkE;
            } else {
                D_8010D2A0.unkC = 0x80;
                D_8010D2A0.unkD = 0x80;
                D_8010D2A0.unkE = 0x80;
            }
            func_80035360(&D_8010D2A0, gOt3[D_800972FC], 0);
        }
        WeaponShop_DrawStock(0);
    }
    if (D_8010D32C == 0x28) {
        if (D_8010D29C == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                Shop_DrawGearStats((D_800F8750[D_8010D34C][D_8010D323] +
                               D_800F8920[0][D_8010D34C]) * 2);
                break;
            case 1:
                Shop_DrawGearStats((D_800F8768[D_8010D34C][D_8010D323] +
                               PRICE_ADJ(D_8010D34C)) * 2);
                break;
            }
            if (gShopFrameCount & 8) {
                i = 0;
                D_8010DB20.unk8 = 8;
                D_8010DB20.unkA = 8;
                D_8010DB20.unkE = 0xD8;
                D_8010DB20.unk6 = -0x5C;
                q = &D_8010DB20;
                for (; i < 2; i++) {
                    q->unkF = i * 8 - 0x80;
                    q->unk4 = i * 0x66 - 0x78;
                    func_80035E30(q, gOt2[D_800972FC], 1);
                }
            }
        }
        func_80035440(&D_8010DAB8, gOt3[D_800972FC], 0);
    }
#ifdef VERSION_JP
    /* JP: the last argument depends on the text, and no next-line icon
       (logic) */
    if (gDlgLineDone != 0) {
        /* REFACTOR(count): a local stops thread_jumps from joining this
           test with the next test of D_8010D29C. */
        s16 on = D_8010D29C;

        if (on != 0) {
            if (gDlgText == D_800FA4F8) {
                Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0);
            } else {
                Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
            }
        }
    } else {
        gDlgLineDone = 1;
        Dlg_ResetText();
    }
    if (D_8010D29C != 0) {
        if (gDlgTextDone != 0) {
            sel = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
    }
#else
    if (gDlgLineDone != 0) {
        if (D_8010D29C != 0) {
            Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
        }
    } else {
        gDlgLineDone = 1;
        Dlg_ResetText();
    }
    if (D_8010D29C != 0) {
        if (gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        } else if (gDlgTextState[6] != 0) {
            sel = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
    }
#endif
    if (D_8010D29C == 0 && D_8010D32C == 0x28) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gSave.unk348 <= D_8010D34C && gSave.unk320 != 0) {
                gDlgText = D_800FA4F8;
            } else {
                gDlgText = D_800FA034;
            }
            gDlgLineDone = 0;
            D_8010D29C = 1;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000003;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            switch (gShopGearKind & 1) {
            case 0:
                if (D_8010D323 != 0) {
                    D_8010D323--;
                } else {
                    D_8010D323 = D_8010D2C8[D_8010D34C] + 1;
                }
                break;
            case 1:
                if (D_8010D323 != 0) {
                    D_8010D323--;
                } else {
                    D_8010D323 = D_8010D2D0[D_8010D34C];
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            switch (gShopGearKind & 1) {
            case 0:
                if (D_8010D323 < D_8010D2C8[D_8010D34C] + 1) {
                    D_8010D323++;
                } else {
                    D_8010D323 = 0;
                }
                break;
            case 1:
                if (D_8010D323 < D_8010D2D0[D_8010D34C]) {
                    D_8010D323++;
                } else {
                    D_8010D323 = 0;
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (D_8010D34C != 0) {
                D_8010D34C--;
            } else {
                D_8010D34C = 2;
            }
            D_8010D323 = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (D_8010D34C < 2) {
                D_8010D34C++;
            } else if (D_8010D34C == 2) {
                D_8010D34C = 0;
            }
            D_8010D323 = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        }
    } else if (D_8010D29C != 0 && gDlgTextDone != 0 && sel != 0) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gShopSlideStep = 0;
                D_8010D322 = 0;
                if (gSave.unk348 > D_8010D34C) {
                    gWeaponShopStep = 0x80000007;
                } else {
                    gWeaponShopStep = 0x80000009;
                    switch (gShopGearKind & 1) {
                    case 0:
                        have = gSave.unk224;
                        tv = gShopWeaponStats[idx = (D_800F8750[D_8010D34C][D_8010D323] +
                                               D_800F8920[0][D_8010D34C]) * 2][0];
                        if (have >= tv * D_8010D2B0) {
                            gSave.unk224 = have - tv * D_8010D2B0;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = D_800F9F04;
                            gWeaponShopStep = 9;
                        }
                        break;
                    case 1:
                        have = gSave.unk224;
                        tv = gShopReflectorStats[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                               PRICE_ADJ(D_8010D34C)) * 2][0];
                        if (have >= tv * D_8010D2B0) {
                            gSave.unk224 = have - tv * D_8010D2B0;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = D_800F9F04;
                            gWeaponShopStep = 9;
                        }
                        break;
                    }
                }
            } else {
                D_8010D29C = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D29C = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
        } else if (gPadRepeat & 0x5000) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}

#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __mulsf3 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void WeaponShop_DrawStock(s32 arg0);
void Shop_DrawGearStats(PS1_PARAM(u8, s32) arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

#ifdef VERSION_JP

/* JP adds the row before the index (text) */
#define PRICE_ADJ(n) (*(gShopRowStarts[1] + (n)))
#else

#define PRICE_ADJ(n) (gShopRowStarts[1][(n)])
#endif

extern u8 gShopGearKind;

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
    GsBOXF *s;
    GsBOXF *p;
    GsBOXF *r;
    Unk24 *q;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gShopSlideFrame = 0;
        gShopPictureSprite.x = 0xEC;
        gShopGearIndex = 0;
        D_8010D2A0.x = -0x90;
        D_8010D2A0.y = -0x50;
        D_8010D2A0.w = 0xA0;
        D_8010D2A0.h = 0x10;
        switch (gSave[0].unk320[0].unk28[0]) {
        case 0:
        case 1:
            gShopStockList = 0;
            break;
        case 2:
            gShopStockList = 1;
            break;
        default:
            gShopStockList = 2;
            break;
        }
        switch (gShopGearKind & 1) {
        case 0:
            Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        case 1:
            Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        }
        D_8010D29C = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        D_8010D2A0.b = 0;
        D_8010D2A0.g = 0;
        D_8010D2A0.r = 0;
        D_8010D29E = 1;
        gShopSlideStep = 0;
        if (gWeaponShopSale != 0) {
            D_8010D2B0 = 0.8f;
        } else {
            D_8010D2B0 = 1.0f;
        }
    }
    if (gSprites[7].x < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        v = Shop_SlideDistance(1, gShopSlideStep);
        gSprites[9].x = v;
        gSprites[8].x = v;
        gSprites[7].x = v;
    } else if (gSprites[7].x == 0x100) {
        if (gShopSlideFrame < 16) {
            gShopSlideFrame++;
        } else {
            ok = 1;
        }
        if (ok) {
            if (D_8010D29C == 0) {
                D_8010D2A0.attribute = 0x50000000;
                D_8010D2A0.x = -0x90;
                D_8010D2A0.w = 0xA0;
                D_8010D2A0.h = 0x10;
                D_8010D2A0.y = gShopGearIndex * 16 - 0x50;
                t = gFrameCount * 8;
                i = t & 0xF8;
                /* REFACTOR(count): three pointers to one record give the
                 * three base copies (v1, a1, a2) that retail uses. */
                s = &D_8010D2A0;
                p = &D_8010D2A0;
                r = &D_8010D2A0;
                if (t & 0x80) {
                    s->b = 0x1F - i;
                } else {
                    s->b = i + 0x20;
                }
                s->r = p->g = r->b;
            } else {
                D_8010D2A0.r = 0x80;
                D_8010D2A0.g = 0x80;
                D_8010D2A0.b = 0x80;
            }
            GsSortBoxFill(&D_8010D2A0, &gOt3[gActiveBuffer], 0);
        }
        WeaponShop_DrawStock(0);
    }
    if (gShopPictureSprite.x == 0x28) {
        if (D_8010D29C == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                Shop_DrawGearStats(PS1_ARG(u8, (gShopWeaponStock[gShopStockList][gShopGearIndex] +
                               gShopRowStarts[0][gShopStockList]) * 2));
                break;
            case 1:
                Shop_DrawGearStats(PS1_ARG(u8, (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                               PRICE_ADJ(gShopStockList)) * 2));
                break;
            }
            if (gShopFrameCount & 8) {
                i = 0;
                gDlgNextIconSprite.w = 8;
                gDlgNextIconSprite.h = 8;
                gDlgNextIconSprite.u = 0xD8;
                gDlgNextIconSprite.y = -0x5C;
                q = &gDlgNextIconSprite;
                for (; i < 2; i++) {
                    q->v = i * 8 - 0x80;
                    q->x = i * 0x66 - 0x78;
                    GsSortFastSprite(q, &gOt2[gActiveBuffer], 1);
                }
            }
        }
        GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 0);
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
        if (gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        } else if (gDlgTextDone != 0) {
            sel = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
    }
#endif
    if (D_8010D29C == 0 && gShopPictureSprite.x == 0x28) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gSave[0].unk320[0].unk28[0] <= gShopStockList && gSave[0].unk320[0].unk0 != 0) {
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
                if (gShopGearIndex != 0) {
                    gShopGearIndex--;
                } else {
                    gShopGearIndex = D_8010D2C8[gShopStockList] + 1;
                }
                break;
            case 1:
                if (gShopGearIndex != 0) {
                    gShopGearIndex--;
                } else {
                    gShopGearIndex = D_8010D2D0[gShopStockList];
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            switch (gShopGearKind & 1) {
            case 0:
                if (gShopGearIndex < D_8010D2C8[gShopStockList] + 1) {
                    gShopGearIndex++;
                } else {
                    gShopGearIndex = 0;
                }
                break;
            case 1:
                if (gShopGearIndex < D_8010D2D0[gShopStockList]) {
                    gShopGearIndex++;
                } else {
                    gShopGearIndex = 0;
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (gShopStockList != 0) {
                gShopStockList--;
            } else {
                gShopStockList = 2;
            }
            gShopGearIndex = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (gShopStockList < 2) {
                gShopStockList++;
            } else if (gShopStockList == 2) {
                gShopStockList = 0;
            }
            gShopGearIndex = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        }
    } else if (D_8010D29C != 0 && gDlgTextDone != 0 && sel != 0) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gShopSlideStep = 0;
                gShopSlideFrame = 0;
                if (gSave[0].unk320[0].unk28[0] > gShopStockList) {
                    gWeaponShopStep = 0x80000007;
                } else {
                    gWeaponShopStep = 0x80000009;
                    switch (gShopGearKind & 1) {
                    case 0:
                        have = gSave[0].unk224;
                        tv = gShopWeaponStats[idx = (gShopWeaponStock[gShopStockList][gShopGearIndex] +
                                               gShopRowStarts[0][gShopStockList]) * 2].price;
                        if (have >= tv * D_8010D2B0) {
                            gSave[0].unk224 = have - tv * D_8010D2B0;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = D_800F9F04;
                            gWeaponShopStep = 9;
                        }
                        break;
                    case 1:
                        have = gSave[0].unk224;
                        tv = gShopReflectorStats[idx = (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                                               PRICE_ADJ(gShopStockList)) * 2].price;
                        if (have >= tv * D_8010D2B0) {
                            gSave[0].unk224 = have - tv * D_8010D2B0;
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

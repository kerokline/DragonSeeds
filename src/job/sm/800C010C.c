#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Portrait_Load(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void Text_Init(void);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_ResetText(void);

void Sprite_Init(Unk24 *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern u8 gShopGearKind;

/* US 0x800C010C */
void WeaponShop_Init(void) {
    s16 i = 0;
    s16 j;
    s16 k;
    s16 ok = 0;
    s16 v;

    Sprite_Init(&gSprites[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    gSprites[7].w = 0xB0;
    gSprites[7].h = 0xE0;
    gSprites[7].x = 0x100;
    gSprites[7].y = -0x68;
    Sprite_Init(&gSprites[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    gSprites[8].w = 0x80;
    gSprites[8].h = 0x20;
    gSprites[8].y = -0x30;
    gSprites[8].x = 0x100;
    Sprite_Init(&gSprites[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    gSprites[9].h = 0x20;
    gSprites[9].w = 0x80;
    gSprites[9].x = 0x100;
    gSprites[9].y = -0x10;
    Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
    Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
    gSprites[2].my = 8;
    gSprites[3].my = 0xC;
    gSprites[3].scaley = 0;
    gSprites[2].scaley = 0;
    Sprite_Init(&gDlgNextIconSprite, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    gDlgNextIconSprite.x = -8;
    gDlgNextIconSprite.y = 0x58;
    gDlgNextIconSprite.w = 0x10;
    gDlgNextIconSprite.h = 0x10;
    Sprite_Init(&gShopPictureSprite, 0x1000000, 0xA, 0, 0, 0x2C0, 0x1F8);
    gShopPictureSprite.w = 0x68;
    gShopPictureSprite.h = 0x68;
    gShopPictureSprite.x = 0x128;
    gShopPictureSprite.y = -0x48;
    Sprite_Init(&D_8010DAF8, 0, 0x1E, 0xB0, 0x38, 0x390, 0x1E5);
    D_8010DAF8.x = -0x168;
    D_8010DAF8.w = 0x50;
    D_8010DAF8.h = 0x10;
    D_8010DAF8.y = -0x60;
    Sprite_Init(&D_8010DB48, 0, 0x1B, 0, 0x70, 0x380, 0x1E9);
    D_8010DB48.w = 0x40;
    D_8010DB48.h = 0x18;
    D_8010DB48.x = 0x30;
    gPanelBox.attribute = 0x40000000;
    Tim_LoadBackground(4);
    Portrait_Load(0);
    gSprites[8].y = -0x30;
    gSprites[9].h = 0x20;
    gSprites[7].x = 0x100;
    gSprites[8].x = 0x100;
    gSprites[9].x = 0x100;
    gSprites[9].y = -0x10;
    Text_Init();
    gShopMenuFrames = 0;
    gShopSlideFrame = 0;
    gShopSlideStep = 0;
    gShopFrameCount = 0;
    gShopMenuOpen = 1;
    gShopMenuCursor = 0;
    gShopGearIndex = 0;
    gShopStockList = 0;
    for (; i < 3; i++) {
        gShopWeaponExtra[i] = 0;
        gShopReflectorExtra[i] = 0;
    }
    if (gShopStockAge[0] == 0) {
        for (i = 0; i < 6; i++) {
            if (gWeaponShopStock[i] < 13) {
                gShopWeaponStock[0][gShopWeaponExtra[0] + 2] = gWeaponShopStock[i];
                gShopWeaponExtra[0]++;
            } else if (gWeaponShopStock[i] < 26) {
                gShopWeaponStock[1][gShopWeaponExtra[1] + 2] = gWeaponShopStock[i] - 13;
                gShopWeaponExtra[1]++;
            } else {
                gShopWeaponStock[2][gShopWeaponExtra[2] + 2] = gWeaponShopStock[i] - 26;
                gShopWeaponExtra[2]++;
            }
        }
    } else {
        gShopStockAge[0] = 0;
        for (i = 0; i < 3;) {
            v = Rng_Range(0x15);
            if (v < 7) {
                for (j = 0; j < gShopWeaponExtra[0] + 2; j++) {
                    ok = 0;
                    if (v == gShopWeaponStock[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[0][gShopWeaponExtra[0] + 2] = v;
                    i++;
                    gShopWeaponExtra[0]++;
                }
            } else if (v < 14) {
                for (j = 0; j < gShopWeaponExtra[1] + 2; j++) {
                    ok = 0;
                    if (v - 7 == gShopWeaponStock[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[1][gShopWeaponExtra[1] + 2] = v - 7;
                    i++;
                    gShopWeaponExtra[1]++;
                }
            } else {
                for (j = 0; j < gShopWeaponExtra[2] + 2; j++) {
                    ok = 0;
                    if (v - 14 == gShopWeaponStock[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[2][gShopWeaponExtra[2] + 2] = v - 14;
                    i++;
                    gShopWeaponExtra[2]++;
                }
            }
        }
        for (i = 0; i < 3;) {
            v = Rng_Range(0x14);
            if (v < 6) {
                for (j = 0; j < gShopWeaponExtra[0] + 2; j++) {
                    ok = 0;
                    if (v + 7 == gShopWeaponStock[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[0][gShopWeaponExtra[0] + 2] = v + 7;
                    i++;
                    gShopWeaponExtra[0]++;
                }
            } else if (v < 12) {
                for (j = 0; j < gShopWeaponExtra[1] + 2; j++) {
                    ok = 0;
                    if (v + 1 == gShopWeaponStock[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[1][gShopWeaponExtra[1] + 2] = v + 1;
                    i++;
                    gShopWeaponExtra[1]++;
                }
            } else {
                for (j = 0; j < gShopWeaponExtra[2] + 2; j++) {
                    ok = 0;
                    if (v - 5 == gShopWeaponStock[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopWeaponStock[2][gShopWeaponExtra[2] + 2] = v - 5;
                    i++;
                    gShopWeaponExtra[2]++;
                }
            }
        }
        k = 0;
        for (i = 0; i < 3; i++) {
            for (j = 2; j < gShopWeaponExtra[i] + 2; j++) {
                gWeaponShopStock[k] = gShopWeaponStock[i][j] + i * 13;
                k++;
            }
        }
    }
    if (gShopStockAge[1] < 2) {
        for (i = 0; i < 7; i++) {
            if (gReflectorShopStock[i] < 8) {
                gShopReflectorStock[0][gShopReflectorExtra[0] + 1] = gReflectorShopStock[i];
                gShopReflectorExtra[0]++;
            } else if (gReflectorShopStock[i] < 18) {
                gShopReflectorStock[1][gShopReflectorExtra[1] + 1] = gReflectorShopStock[i] - 8;
                gShopReflectorExtra[1]++;
            } else {
                gShopReflectorStock[2][gShopReflectorExtra[2] + 1] = gReflectorShopStock[i] - 18;
                gShopReflectorExtra[2]++;
            }
        }
    } else {
        gShopStockAge[1] = 0;
        for (i = 0; i < 7;) {
            v = Rng_Range(0x1E);
            if (v < 8) {
                for (j = 0; j < gShopReflectorExtra[0] + 1; j++) {
                    ok = 0;
                    if (v == gShopReflectorStock[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopReflectorStock[0][gShopReflectorExtra[0] + 1] = v;
                    i++;
                    gShopReflectorExtra[0]++;
                }
            } else if (v < 18) {
                for (j = 0; j < gShopReflectorExtra[1] + 1; j++) {
                    ok = 0;
                    if (v - 8 == gShopReflectorStock[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopReflectorStock[1][gShopReflectorExtra[1] + 1] = v - 8;
                    i++;
                    gShopReflectorExtra[1]++;
                }
            } else {
                for (j = 0; j < gShopReflectorExtra[2] + 1; j++) {
                    ok = 0;
                    if (v - 18 == gShopReflectorStock[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    gShopReflectorStock[2][gShopReflectorExtra[2] + 1] = v - 18;
                    i++;
                    gShopReflectorExtra[2]++;
                }
            }
        }
        k = 0;
        for (i = 0; i < 3; i++) {
            for (j = 1; j < gShopReflectorExtra[i] + 1; j++) {
                if (i == 2) {
#ifdef VERSION_JP
                    /* JP indexes the row with i, not with the constant 2. */
                    gReflectorShopStock[k] = gShopReflectorStock[i][j] + 18;
#else
                    gReflectorShopStock[k] = gShopReflectorStock[2][j] + 18;
#endif
                } else {
                    gReflectorShopStock[k] = gShopReflectorStock[i][j] + i * 8;
                }
                k++;
            }
        }
    }
    Dlg_ResetText();
    gChoiceCursor = 0;
    gShopGearKind = 0;
    gWeaponShopSale = 0;
    gWeaponShopStep = 0x80000001;
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
}

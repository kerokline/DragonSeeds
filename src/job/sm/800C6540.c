#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Load(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Text_Init(void);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Dlg_ResetText(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern u8 gShopGearKind;

/* US 0x800C6540 */
void JunkShop_Init(void) {
    s16 i;
    s32 n;

    Sprite_Init(&gSprites[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    gSprites[7].w = 0xB0;
    gSprites[7].h = 0xE0;
    gSprites[7].x = 0x100;
    gSprites[7].y = -0x68;
    Sprite_Init(&gSprites[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    gSprites[8].w = 0x80;
    gSprites[8].h = 0x20;
    gSprites[8].x = 0x100;
    gSprites[8].y = -0x30;
    Sprite_Init(&gSprites[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    gSprites[9].w = 0x80;
    gSprites[9].h = 0x20;
    gSprites[9].x = 0x100;
    gSprites[9].y = -0x10;
    Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
    Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
    gSprites[2].my = 8;
    gSprites[3].my = 0xC;
    gSprites[3].scaley = 0;
    gSprites[2].scaley = 0;
    Sprite_Init(&gDlgNextIconSprite, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    gDlgNextIconSprite.w = 0x10;
    gDlgNextIconSprite.h = 0x10;
    gDlgNextIconSprite.x = -8;
    gDlgNextIconSprite.y = 0x58;
    Sprite_Init(&gShopPictureSprite, 0x1000000, 0xA, 0, 0, 0x2C0, 0x1F9);
    gShopPictureSprite.w = 0x68;
    gShopPictureSprite.h = 0x68;
    gShopPictureSprite.y = -0x4C;
    Sprite_Init(&D_8010DB48, 0, 0x1B, 0, 0x70, 0x380, 0x1E9);
    D_8010DB48.w = 0x40;
    D_8010DB48.h = 0x18;
    D_8010DB48.x = 0x30;
    WIDE_ANCHOR(WIDE_RIGHT);
    for (i = 0; i < 2; i++) {
        D_8010DB48.y = i * 24 + 0x38;
        GsSortSprite(&D_8010DB48, &gOt2[gActiveBuffer], 1);
    }
    WIDE_ANCHOR(WIDE_CENTER);
    gPanelBox.attribute = 0x40000000;
    Tim_LoadBackground(4);
    Portrait_Load(0);
    gSprites[7].x = 0x100;
    gSprites[8].x = 0x100;
    gSprites[8].y = -0x30;
    gSprites[9].h = 0x20;
    gSprites[9].x = 0x100;
    gSprites[9].y = -0x10;
    Text_Init();
    gShopMenuFrames = 0;
    gShopSlideFrame = 0;
    gShopSlideStep = 0;
    gShopFrameCount = 0;
    gShopMenuOpen = 1;
    gShopMenuCursor = 0;
    gJunkItemsLeft = 3;
    if (!((gSave[0].unk238 & 2) && gSave[0].unk320[0].rank[0] == 1 && gSave[0].unk320[0].rank[1] == 0) &&
        gSave[0].unk238 >= 2) {
        gSave[0].unk238 = 0;
    }
    if (gSave[0].unk238 == 0) {
        gJunkItemCursor = 0;
        gJunkDayItems[0] = Rng_Range(10);
        gJunkDayItems[1] = Rng_Range(10);
        while (gJunkDayItems[0] == gJunkDayItems[1]) {
            gJunkDayItems[1] = Rng_Range(10);
        }
        Tim_LoadEntryAt(gJunkDayItems[0] + 6, 0x280, 0, 0x2C0, 0x1F9);
        Tim_LoadEntryAt(gJunkDayItems[1] + 6, 0x280, 0x68, 0x2C0, 0x1FA);
    } else {
        gShopGearKind = Rng_Range(2);
        n = Rng_Range(9);
        gShopGearIndex = (n + 0x29 - gShopGearKind * 11) * 2;
        Tim_LoadEntryAt((s16)n + (0x60 - gShopGearKind * 50), 0x280, 0, 0x2C0, 0x1F9);
        gShopStockList = 2;
    }
    Dlg_ResetText();
    gChoiceCursor = 0;
    if ((gSave[0].unk238 & 2) && gSave[0].unk320[0].rank[0] == 1 && gSave[0].unk320[0].rank[1] == 0) {
        gJunkShopStep = 0x8000000B;
    } else {
        gJunkShopStep = 0x80000001;
    }
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
}

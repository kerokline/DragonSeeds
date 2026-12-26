#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Load(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Text_Init(void);

void Dlg_ResetText(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

#ifndef PSX
/* The two boosts of the Nursery on a host (sm.h). */
u8 gNurseryBoostsHost[3];
#endif

/* US 0x800CB8CC */
void Lab_Init(void) {
    Sprite_Init(&gSprites[6], 0x1000000, 0, 0, 0, 0x2C0, 0x1F0);
    Sprite_Init(&gSprites[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    gSprites[7].w = 0xB0;
    gSprites[7].h = 0xE0;
    gSprites[7].x = 0xC4;
    gSprites[7].y = -0x68;
    Sprite_Init(&gSprites[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    gSprites[8].w = 0x80;
    gSprites[8].h = 0x20;
    gSprites[8].x = 0xC4;
    gSprites[8].y = -0x30;
    Sprite_Init(&gSprites[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    gSprites[9].w = 0x80;
    gSprites[9].h = 0x20;
    gSprites[9].x = 0xC4;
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
    Sprite_Init(&D_8010DAF8, 0, 0x19, 0, 0x70, 0x3A0, 0x1E1);
    D_8010DAF8.x = -0x154;
    D_8010DAF8.y = -0x58;
    D_8010DAF8.w = 0x80;
    D_8010DAF8.h = 0x58;
    Sprite_Init(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    gPanelBox.attribute = 0x40000000;
    Tim_LoadBackground(0x10);
    Portrait_Load(0);
    gSprites[7].x = 0xC4;
    gSprites[8].x = 0xC4;
    gSprites[8].y = -0x30;
    gSprites[9].h = 0x20;
    gSprites[9].x = 0xC4;
    gSprites[9].y = -0x10;
    Tim_LoadEntryAt(0x14, 0x260, 0x60, 0x2C0, 0x1F8);
    Tim_LoadEntryAt(0x15, 0x2C0, 0, 0x2C0, 0x1F9);
    Tim_LoadEntryAt(0x1F, 0x240, 0x170, 0x3A0, 0x1E1);
    Tim_LoadEntryAt(0x20, 0x240, 0x1C8, 0x3A0, 0x1E2);
    Text_Init();
    gLabSlideFrame = 0;
    gShopMenuFrames = 0;
    gShopSlideStep = 0;
    gShopFrameCount = 0;
    gShopMenuOpen = 1;
    gShopMenuCursor = 0;
    gBreedPhrase = 0;
    gBreedPhraseFlags = 0;
    Dlg_ResetText();
    gBreedTanksReady = 0;
    gRemakeReady = 0;
    gNurseryBoosts[1] = 0;
    gNurseryBoosts[0] = 0;
    gNurseryBoostCursor = 0;
    gNameEntryX = 0x240;
    gBreedNameSum = 0;
    gBreedSpecies = 0;
    gChoiceCursor = 0;
    gLabRoom = 0x80000001;
    gReceptionStep = 0x80000000;
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
}

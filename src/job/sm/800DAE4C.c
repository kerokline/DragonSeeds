/* SpecialGame_Init, JOB/SM.X US 0x800DAE4C. */
#include "sm.h"

void SetPolyG4(POLY_G4 *arg0);
void SetSemiTrans(POLY_G4 *arg0, s32 arg1);
void SetShadeTex(POLY_G4 *arg0, s32 arg1);

/* The two marker sprites have other places and another texture row on JP. */
#ifdef VERSION_JP
#define SG_X0 -0x98
#define SG_Y0 0x44
#define SG_V0 0xC0
#define SG_X1 -0x68
#define SG_Y1 0x34
#define SG_V1 0xB0
#else
#define SG_X0 -0x48
#define SG_Y0 0x36
#define SG_V0 0xD0
#define SG_X1 -0x48
#define SG_Y1 0x36
#define SG_V1 0xD0
#endif

/* US 0x800DAE4C */
void SpecialGame_Init(void) {
    s16 i = 0;
    s32 f1, f2;

    for (; i < 2; i++) {
        gMiniGameBackSprites[i].tpage = i * 2 + 7;
        f1 = 0x1000000;
        f2 = 0x8000000;
        gMiniGameBackSprites[i].cx = 0x2C0;
        gMiniGameBackSprites[i].cy = 0x1F0;
        gMiniGameBackSprites[i].v = 0;
        gMiniGameBackSprites[i].u = 0;
        gMiniGameBackSprites[i].w = 0x100 - i * 0xC0;
        gMiniGameBackSprites[i].h = 0xF0;
        gMiniGameBackSprites[i].x = i * 256 - 0xA0;
        gMiniGameBackSprites[i].y = -0x78;
        gMiniGameBackSprites[i].attribute |= 0x40;
        gMiniGameBackSprites[i].attribute |= f1;
        gMiniGameBackSprites[i].attribute |= f2;
    }

    SetPolyG4(&gMiniGameTextBox);
    SetSemiTrans(&gMiniGameTextBox, 1);
    SetShadeTex(&gMiniGameTextBox, 1);
    gMiniGameTextBox.x0 = -0xA0 - WIDE_COLUMNS;
    gMiniGameTextBox.y0 = 0x34;
    gMiniGameTextBox.x1 = 0xA0 + WIDE_COLUMNS;
    gMiniGameTextBox.y1 = 0x34;
    gMiniGameTextBox.x2 = -0xA0 - WIDE_COLUMNS;
    gMiniGameTextBox.y2 = 0x78;
    gMiniGameTextBox.x3 = 0xA0 + WIDE_COLUMNS;
    gMiniGameTextBox.y3 = 0x78;
    gMiniGameTextBox.r0 = 0;
    gMiniGameTextBox.g0 = 0x32;
    gMiniGameTextBox.b0 = 0x96;
    gMiniGameTextBox.r1 = 0;
    gMiniGameTextBox.g1 = 0x32;
    gMiniGameTextBox.b1 = 0x96;
    gMiniGameTextBox.r2 = 0;
    gMiniGameTextBox.g2 = 0;
    gMiniGameTextBox.b2 = 0;
    gMiniGameTextBox.r3 = 0;
    gMiniGameTextBox.g3 = 0;
    gMiniGameTextBox.b3 = 0;

    D_8010DDF0.tpage = 0xC;
    D_8010DDF0.x = -0x20;
    D_8010DDF0.y = -0x60;
    D_8010DDF0.attribute |= 0x40;
    D_8010DDF0.attribute |= 0x8000000;
    D_8010DDF0.u = gTileGameRects[0].x;
    D_8010DDF0.v = gTileGameRects[0].y;
    D_8010DDF0.w = gTileGameRects[0].w;
    D_8010DDF0.h = gTileGameRects[0].h;
    D_8010DDF0.cx = 0x3B0;
    D_8010DDF0.cy = 0x1E3;
    D_8010DDF0.scaley = 0x1000;
    D_8010DDF0.scalex = 0x1000;
    D_8010DDF0.rotate = 0;
    D_8010DC50[1].tpage = 0xC;
    D_8010DC50[1].x = 0x88;
    D_8010DC50[1].y = -0x50;
    D_8010DC50[1].cx = 0x3B0;
    D_8010DC50[1].cy = 0x1E0;
    D_8010DC50[1].scaley = 0x1000;
    D_8010DC50[1].scalex = 0x1000;
    D_8010DC50[1].rotate = 0;
    D_8010DC50[1].attribute |= 0x40;
    D_8010DC50[1].attribute |= 0x8000000;
    D_8010DC50[1].u = gTileGameRects[1].x;
    D_8010DC50[1].v = gTileGameRects[1].y;
    D_8010DC50[1].w = gTileGameRects[1].w;
    D_8010DC50[1].h = gTileGameRects[1].h;
    D_8010DC50[0].tpage = 0xC;
    D_8010DC50[0].x = -0x20;
    D_8010DC50[0].y = -0x50;
    D_8010DC50[0].attribute |= 0x40;
    D_8010DC50[0].attribute |= 0x8000000;
    D_8010DC50[0].u = gTileGameRects[2].x;
    D_8010DC50[0].v = gTileGameRects[2].y;
    D_8010DC50[0].w = gTileGameRects[2].w;
    D_8010DC50[0].h = gTileGameRects[2].h;
    D_8010DC50[0].cx = 0x3B0;
    D_8010DC50[0].cy = 0x1E0;
    D_8010DC50[0].scaley = 0x1000;
    D_8010DC50[0].scalex = 0x1000;
    D_8010DC50[0].rotate = 0;
    D_8010DEA8[0].tpage = 0xC;
    D_8010DEA8[0].x = -0x20;
    D_8010DEA8[0].y = 0x18;
    D_8010DEA8[0].cx = 0x3B0;
    D_8010DEA8[0].cy = 0x1E0;
    D_8010DEA8[0].scaley = 0x1000;
    D_8010DEA8[0].scalex = 0x1000;
    D_8010DEA8[0].rotate = 0;
    D_8010DEA8[0].attribute |= 0x40;
    D_8010DEA8[0].attribute |= 0x8000000;
    D_8010DEA8[0].u = gTileGameRects[3].x;
    D_8010DEA8[0].v = gTileGameRects[3].y;
    D_8010DEA8[0].w = gTileGameRects[3].w;
    D_8010DEA8[0].h = gTileGameRects[3].h;
    D_8010DC50[2].tpage = 0xC;
    D_8010DC50[2].x = -0x20;
    D_8010DC50[2].y = -0x60;
    D_8010DC50[2].attribute |= 0x40;
    D_8010DC50[2].attribute |= 0x8000000;
    D_8010DC50[2].u = gTileGameRects[4].x;
    D_8010DC50[2].v = gTileGameRects[4].y;
    D_8010DC50[2].w = gTileGameRects[4].w;
    D_8010DC50[2].h = gTileGameRects[4].h;
    D_8010DC50[2].cx = 0x3B0;
    D_8010DC50[2].cy = 0x1E0;
    D_8010DC50[2].scaley = 0x1000;
    D_8010DC50[2].scalex = 0x1000;
    D_8010DC50[2].rotate = 0;
    D_8010DBC0[0].tpage = 0xC;
    D_8010DBC0[0].x = -0x18;
    D_8010DBC0[0].y = -0x59;
    D_8010DBC0[0].attribute |= 0x40;
    D_8010DBC0[0].attribute |= 0x8000000;
    D_8010DBC0[0].attribute |= 0x40000000;
    D_8010DBC0[0].u = gTileGameRects[6].x;
    D_8010DBC0[0].v = gTileGameRects[6].y;
    D_8010DBC0[0].w = gTileGameRects[6].w;
    D_8010DBC0[0].h = gTileGameRects[6].h;
    D_8010DBC0[0].cx = 0x3B0;
    D_8010DBC0[0].cy = 0x1E2;
    D_8010DBC0[0].scaley = 0x1000;
    D_8010DBC0[0].scalex = 0x1000;
    D_8010DBC0[0].rotate = 0;
    D_8010DBC0[1].tpage = 0xC;
    D_8010DBC0[1].x = -0x18;
    D_8010DBC0[1].y = -0x30;
    D_8010DBC0[1].attribute |= 0x40;
    D_8010DBC0[1].attribute |= 0x8000000;
    D_8010DBC0[1].attribute |= 0x40000000;
    D_8010DBC0[1].u = gTileGameRects[7].x;
    D_8010DBC0[1].v = gTileGameRects[7].y;
    D_8010DBC0[1].w = gTileGameRects[7].w;
    D_8010DBC0[1].h = gTileGameRects[7].h;
    D_8010DBC0[1].cx = 0x3B0;
    D_8010DBC0[1].cy = 0x1E4;
    D_8010DBC0[1].scaley = 0x1000;
    D_8010DBC0[1].scalex = 0x1000;
    D_8010DBC0[1].rotate = 0;
    D_8010DBC0[2].tpage = 0xC;
    D_8010DBC0[2].x = -0x18;
    D_8010DBC0[2].y = -7;
    D_8010DBC0[2].attribute |= 0x40;
    D_8010DBC0[2].attribute |= 0x8000000;
    D_8010DBC0[2].attribute |= 0x40000000;
    D_8010DBC0[2].u = gTileGameRects[8].x;
    D_8010DBC0[2].v = gTileGameRects[8].y;
    D_8010DBC0[2].w = gTileGameRects[8].w;
    D_8010DBC0[2].h = gTileGameRects[8].h;
    D_8010DBC0[2].cx = 0x3B0;
    D_8010DBC0[2].cy = 0x1E5;
    D_8010DBC0[2].scaley = 0x1000;
    D_8010DBC0[2].scalex = 0x1000;
    D_8010DBC0[2].rotate = 0;
    D_8010DBC0[3].tpage = 0xC;
    D_8010DBC0[3].attribute |= 0x40;
    D_8010DBC0[3].attribute |= 0x8000000;
    D_8010DBC0[3].u = gTileGameRects[9].x;
    D_8010DBC0[3].v = gTileGameRects[9].y;
    D_8010DBC0[3].w = gTileGameRects[9].w;
    D_8010DBC0[3].h = gTileGameRects[9].h;
    D_8010DBC0[3].cx = 0x3B0;
    D_8010DBC0[3].cy = 0x1E6;
    D_8010DBC0[3].scaley = 0x1000;
    D_8010DBC0[3].scalex = 0x1000;
    D_8010DBC0[3].rotate = 0;

    gMiniGameRoundSprite.tpage = 0xB;
    gMiniGameRoundSprite.x = -0x78;
    gMiniGameRoundSprite.y = -0x60;
    gMiniGameRoundSprite.cx = 0x3A0;
    gMiniGameRoundSprite.cy = 0x1E1;
    gMiniGameRoundSprite.attribute |= 0x40;
    gMiniGameRoundSprite.attribute |= 0x8000000;
    gMiniGameRoundSprite.u = gMiniGameRects[(u16)gMiniGame.unk0].x;
    gMiniGameRoundSprite.v = gMiniGameRects[(u16)gMiniGame.unk0].y;
    gMiniGameRoundSprite.w = gMiniGameRects[(u16)gMiniGame.unk0].w;
    gMiniGameRoundSprite.h = gMiniGameRects[(u16)gMiniGame.unk0].h;
    gMiniGameScoreSprites[1].attribute |= 0x40;
    gMiniGameScoreSprites[1].attribute |= 0x8000000;
    gMiniGameScoreSprites[1].tpage = 0xB;
    gMiniGameScoreSprites[1].x = -0x58;
    gMiniGameScoreSprites[1].y = -0x40;
    gMiniGameScoreSprites[1].cx = 0x3A0;
    gMiniGameScoreSprites[1].cy = 0x1E1;
    gMiniGameScoreSprites[1].u = gMiniGameRects[7].x;
    gMiniGameScoreSprites[1].v = gMiniGameRects[7].y;
    gMiniGameScoreSprites[1].w = gMiniGameRects[7].w;
    gMiniGameScoreSprites[1].h = gMiniGameRects[7].h;
    gMiniGameScoreSprites[0].attribute |= 0x40;
    gMiniGameScoreSprites[0].attribute |= 0x8000000;
    gMiniGameScoreSprites[0].tpage = 0xB;
    gMiniGameScoreSprites[0].x = -0x68;
    gMiniGameScoreSprites[0].y = -0x48;
    gMiniGameScoreSprites[0].cx = 0x3A0;
    gMiniGameScoreSprites[0].cy = 0x1E1;
    gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].x;
    gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].y;
    gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].w;
    gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].h;
    D_8010DDA0.attribute |= 0x40;
    D_8010DDA0.attribute |= 0x8000000;
    D_8010DDA0.tpage = 0xB;
    D_8010DDA0.x = -0x78;
    D_8010DDA0.y = -0x48;
    D_8010DDA0.cx = 0x3A0;
    D_8010DDA0.cy = 0x1E1;
    D_8010DDA0.u = gMiniGameRects[gMiniGameScoreDigits[1]].x;
    D_8010DDA0.v = gMiniGameRects[gMiniGameScoreDigits[1]].y;
    D_8010DDA0.w = gMiniGameRects[gMiniGameScoreDigits[1]].w;
    D_8010DDA0.h = gMiniGameRects[gMiniGameScoreDigits[1]].h;
    D_8010DE60[0].attribute |= 0x40;
    D_8010DE60[0].attribute |= 0x8000000;
    D_8010DE60[0].tpage = 0xB;
    D_8010DE60[0].x = -0x78;
    D_8010DE60[0].y = -0x48;
    D_8010DE60[0].cx = 0x3A0;
    D_8010DE60[0].cy = 0x1E1;
    D_8010DE60[0].u = gMiniGameRects[gMiniGameScoreDigits[2]].x;
    D_8010DE60[0].v = gMiniGameRects[gMiniGameScoreDigits[2]].y;
    D_8010DE60[0].w = gMiniGameRects[gMiniGameScoreDigits[2]].w;
    D_8010DE60[0].h = gMiniGameRects[gMiniGameScoreDigits[2]].h;

    gMiniGameButtonIcons[0].attribute |= 0x40;
    gMiniGameButtonIcons[0].attribute |= 0x8000000;
    gMiniGameButtonIcons[0].tpage = 0x1C;
    gMiniGameButtonIcons[0].u = 0xF0;
    gMiniGameButtonIcons[0].v = SG_V0;
    gMiniGameButtonIcons[0].cx = 0x380;
    gMiniGameButtonIcons[0].cy = 0x1E4;
    gMiniGameButtonIcons[0].w = 0x10;
    gMiniGameButtonIcons[0].h = 0x10;
    gMiniGameButtonIcons[0].x = SG_X0;
    gMiniGameButtonIcons[0].y = SG_Y0;
    gMiniGameButtonIcons[1].attribute |= 0x40;
    gMiniGameButtonIcons[1].attribute |= 0x8000000;
    gMiniGameButtonIcons[1].tpage = 0x1C;
    gMiniGameButtonIcons[1].u = 0xF0;
    gMiniGameButtonIcons[1].v = SG_V1;
    gMiniGameButtonIcons[1].cx = 0x380;
    gMiniGameButtonIcons[1].cy = 0x1E4;
    gMiniGameButtonIcons[1].w = 0x10;
    gMiniGameButtonIcons[1].h = 0x10;
    gMiniGameButtonIcons[1].x = SG_X1;
    gMiniGameButtonIcons[1].y = SG_Y1;
}

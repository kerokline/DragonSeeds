/* SpecialGame_Init, JOB/SM.X US 0x800DAE4C. */
#include "sm.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk8;

/* A PsyQ POLY_G4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

void func_80049A40(POLY_G4 *arg0);
void func_800499C0(POLY_G4 *arg0, s32 arg1);
void func_800499F0(POLY_G4 *arg0, s32 arg1);

extern POLY_G4 gMiniGameTextBox;
extern Unk24 gMiniGameBackSprites[];
extern Unk24 D_8010DDF0;
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DEA8[];
extern Unk24 D_8010DBC0[];
extern Unk24 gMiniGameRoundSprite;
extern Unk24 D_8010DD30[];
extern Unk24 D_8010DDA0;
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DE18[];
extern UnkAE40 gMiniGame;
extern Unk8 gTileGameRects[];
extern Unk8 gMiniGameRects[];
extern u16 D_8010CDF0[];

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
        gMiniGameBackSprites[i].unkC = i * 2 + 7;
        f1 = 0x1000000;
        f2 = 0x8000000;
        gMiniGameBackSprites[i].unk10 = 0x2C0;
        gMiniGameBackSprites[i].unk12 = 0x1F0;
        gMiniGameBackSprites[i].unkF = 0;
        gMiniGameBackSprites[i].unkE = 0;
        gMiniGameBackSprites[i].unk8 = 0x100 - i * 0xC0;
        gMiniGameBackSprites[i].unkA = 0xF0;
        gMiniGameBackSprites[i].unk4 = i * 256 - 0xA0;
        gMiniGameBackSprites[i].unk6 = -0x78;
        gMiniGameBackSprites[i].unk0 |= 0x40;
        gMiniGameBackSprites[i].unk0 |= f1;
        gMiniGameBackSprites[i].unk0 |= f2;
    }

    func_80049A40(&gMiniGameTextBox);
    func_800499C0(&gMiniGameTextBox, 1);
    func_800499F0(&gMiniGameTextBox, 1);
    gMiniGameTextBox.x0 = -0xA0;
    gMiniGameTextBox.y0 = 0x34;
    gMiniGameTextBox.x1 = 0xA0;
    gMiniGameTextBox.y1 = 0x34;
    gMiniGameTextBox.x2 = -0xA0;
    gMiniGameTextBox.y2 = 0x78;
    gMiniGameTextBox.x3 = 0xA0;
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

    D_8010DDF0.unkC = 0xC;
    D_8010DDF0.unk4 = -0x20;
    D_8010DDF0.unk6 = -0x60;
    D_8010DDF0.unk0 |= 0x40;
    D_8010DDF0.unk0 |= 0x8000000;
    D_8010DDF0.unkE = gTileGameRects[0].unk0;
    D_8010DDF0.unkF = gTileGameRects[0].unk2;
    D_8010DDF0.unk8 = gTileGameRects[0].unk4;
    D_8010DDF0.unkA = gTileGameRects[0].unk6;
    D_8010DDF0.unk10 = 0x3B0;
    D_8010DDF0.unk12 = 0x1E3;
    D_8010DDF0.unk1E = 0x1000;
    D_8010DDF0.unk1C = 0x1000;
    D_8010DDF0.unk20 = 0;
    D_8010DC50[1].unkC = 0xC;
    D_8010DC50[1].unk4 = 0x88;
    D_8010DC50[1].unk6 = -0x50;
    D_8010DC50[1].unk10 = 0x3B0;
    D_8010DC50[1].unk12 = 0x1E0;
    D_8010DC50[1].unk1E = 0x1000;
    D_8010DC50[1].unk1C = 0x1000;
    D_8010DC50[1].unk20 = 0;
    D_8010DC50[1].unk0 |= 0x40;
    D_8010DC50[1].unk0 |= 0x8000000;
    D_8010DC50[1].unkE = gTileGameRects[1].unk0;
    D_8010DC50[1].unkF = gTileGameRects[1].unk2;
    D_8010DC50[1].unk8 = gTileGameRects[1].unk4;
    D_8010DC50[1].unkA = gTileGameRects[1].unk6;
    D_8010DC50[0].unkC = 0xC;
    D_8010DC50[0].unk4 = -0x20;
    D_8010DC50[0].unk6 = -0x50;
    D_8010DC50[0].unk0 |= 0x40;
    D_8010DC50[0].unk0 |= 0x8000000;
    D_8010DC50[0].unkE = gTileGameRects[2].unk0;
    D_8010DC50[0].unkF = gTileGameRects[2].unk2;
    D_8010DC50[0].unk8 = gTileGameRects[2].unk4;
    D_8010DC50[0].unkA = gTileGameRects[2].unk6;
    D_8010DC50[0].unk10 = 0x3B0;
    D_8010DC50[0].unk12 = 0x1E0;
    D_8010DC50[0].unk1E = 0x1000;
    D_8010DC50[0].unk1C = 0x1000;
    D_8010DC50[0].unk20 = 0;
    D_8010DEA8[0].unkC = 0xC;
    D_8010DEA8[0].unk4 = -0x20;
    D_8010DEA8[0].unk6 = 0x18;
    D_8010DEA8[0].unk10 = 0x3B0;
    D_8010DEA8[0].unk12 = 0x1E0;
    D_8010DEA8[0].unk1E = 0x1000;
    D_8010DEA8[0].unk1C = 0x1000;
    D_8010DEA8[0].unk20 = 0;
    D_8010DEA8[0].unk0 |= 0x40;
    D_8010DEA8[0].unk0 |= 0x8000000;
    D_8010DEA8[0].unkE = gTileGameRects[3].unk0;
    D_8010DEA8[0].unkF = gTileGameRects[3].unk2;
    D_8010DEA8[0].unk8 = gTileGameRects[3].unk4;
    D_8010DEA8[0].unkA = gTileGameRects[3].unk6;
    D_8010DC50[2].unkC = 0xC;
    D_8010DC50[2].unk4 = -0x20;
    D_8010DC50[2].unk6 = -0x60;
    D_8010DC50[2].unk0 |= 0x40;
    D_8010DC50[2].unk0 |= 0x8000000;
    D_8010DC50[2].unkE = gTileGameRects[4].unk0;
    D_8010DC50[2].unkF = gTileGameRects[4].unk2;
    D_8010DC50[2].unk8 = gTileGameRects[4].unk4;
    D_8010DC50[2].unkA = gTileGameRects[4].unk6;
    D_8010DC50[2].unk10 = 0x3B0;
    D_8010DC50[2].unk12 = 0x1E0;
    D_8010DC50[2].unk1E = 0x1000;
    D_8010DC50[2].unk1C = 0x1000;
    D_8010DC50[2].unk20 = 0;
    D_8010DBC0[0].unkC = 0xC;
    D_8010DBC0[0].unk4 = -0x18;
    D_8010DBC0[0].unk6 = -0x59;
    D_8010DBC0[0].unk0 |= 0x40;
    D_8010DBC0[0].unk0 |= 0x8000000;
    D_8010DBC0[0].unk0 |= 0x40000000;
    D_8010DBC0[0].unkE = gTileGameRects[6].unk0;
    D_8010DBC0[0].unkF = gTileGameRects[6].unk2;
    D_8010DBC0[0].unk8 = gTileGameRects[6].unk4;
    D_8010DBC0[0].unkA = gTileGameRects[6].unk6;
    D_8010DBC0[0].unk10 = 0x3B0;
    D_8010DBC0[0].unk12 = 0x1E2;
    D_8010DBC0[0].unk1E = 0x1000;
    D_8010DBC0[0].unk1C = 0x1000;
    D_8010DBC0[0].unk20 = 0;
    D_8010DBC0[1].unkC = 0xC;
    D_8010DBC0[1].unk4 = -0x18;
    D_8010DBC0[1].unk6 = -0x30;
    D_8010DBC0[1].unk0 |= 0x40;
    D_8010DBC0[1].unk0 |= 0x8000000;
    D_8010DBC0[1].unk0 |= 0x40000000;
    D_8010DBC0[1].unkE = gTileGameRects[7].unk0;
    D_8010DBC0[1].unkF = gTileGameRects[7].unk2;
    D_8010DBC0[1].unk8 = gTileGameRects[7].unk4;
    D_8010DBC0[1].unkA = gTileGameRects[7].unk6;
    D_8010DBC0[1].unk10 = 0x3B0;
    D_8010DBC0[1].unk12 = 0x1E4;
    D_8010DBC0[1].unk1E = 0x1000;
    D_8010DBC0[1].unk1C = 0x1000;
    D_8010DBC0[1].unk20 = 0;
    D_8010DBC0[2].unkC = 0xC;
    D_8010DBC0[2].unk4 = -0x18;
    D_8010DBC0[2].unk6 = -7;
    D_8010DBC0[2].unk0 |= 0x40;
    D_8010DBC0[2].unk0 |= 0x8000000;
    D_8010DBC0[2].unk0 |= 0x40000000;
    D_8010DBC0[2].unkE = gTileGameRects[8].unk0;
    D_8010DBC0[2].unkF = gTileGameRects[8].unk2;
    D_8010DBC0[2].unk8 = gTileGameRects[8].unk4;
    D_8010DBC0[2].unkA = gTileGameRects[8].unk6;
    D_8010DBC0[2].unk10 = 0x3B0;
    D_8010DBC0[2].unk12 = 0x1E5;
    D_8010DBC0[2].unk1E = 0x1000;
    D_8010DBC0[2].unk1C = 0x1000;
    D_8010DBC0[2].unk20 = 0;
    D_8010DBC0[3].unkC = 0xC;
    D_8010DBC0[3].unk0 |= 0x40;
    D_8010DBC0[3].unk0 |= 0x8000000;
    D_8010DBC0[3].unkE = gTileGameRects[9].unk0;
    D_8010DBC0[3].unkF = gTileGameRects[9].unk2;
    D_8010DBC0[3].unk8 = gTileGameRects[9].unk4;
    D_8010DBC0[3].unkA = gTileGameRects[9].unk6;
    D_8010DBC0[3].unk10 = 0x3B0;
    D_8010DBC0[3].unk12 = 0x1E6;
    D_8010DBC0[3].unk1E = 0x1000;
    D_8010DBC0[3].unk1C = 0x1000;
    D_8010DBC0[3].unk20 = 0;

    gMiniGameRoundSprite.unkC = 0xB;
    gMiniGameRoundSprite.unk4 = -0x78;
    gMiniGameRoundSprite.unk6 = -0x60;
    gMiniGameRoundSprite.unk10 = 0x3A0;
    gMiniGameRoundSprite.unk12 = 0x1E1;
    gMiniGameRoundSprite.unk0 |= 0x40;
    gMiniGameRoundSprite.unk0 |= 0x8000000;
    gMiniGameRoundSprite.unkE = gMiniGameRects[(u16)gMiniGame.unk0].unk0;
    gMiniGameRoundSprite.unkF = gMiniGameRects[(u16)gMiniGame.unk0].unk2;
    gMiniGameRoundSprite.unk8 = gMiniGameRects[(u16)gMiniGame.unk0].unk4;
    gMiniGameRoundSprite.unkA = gMiniGameRects[(u16)gMiniGame.unk0].unk6;
    D_8010DD30[1].unk0 |= 0x40;
    D_8010DD30[1].unk0 |= 0x8000000;
    D_8010DD30[1].unkC = 0xB;
    D_8010DD30[1].unk4 = -0x58;
    D_8010DD30[1].unk6 = -0x40;
    D_8010DD30[1].unk10 = 0x3A0;
    D_8010DD30[1].unk12 = 0x1E1;
    D_8010DD30[1].unkE = gMiniGameRects[7].unk0;
    D_8010DD30[1].unkF = gMiniGameRects[7].unk2;
    D_8010DD30[1].unk8 = gMiniGameRects[7].unk4;
    D_8010DD30[1].unkA = gMiniGameRects[7].unk6;
    D_8010DD30[0].unk0 |= 0x40;
    D_8010DD30[0].unk0 |= 0x8000000;
    D_8010DD30[0].unkC = 0xB;
    D_8010DD30[0].unk4 = -0x68;
    D_8010DD30[0].unk6 = -0x48;
    D_8010DD30[0].unk10 = 0x3A0;
    D_8010DD30[0].unk12 = 0x1E1;
    D_8010DD30[0].unkE = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk0;
    D_8010DD30[0].unkF = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk2;
    D_8010DD30[0].unk8 = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk4;
    D_8010DD30[0].unkA = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk6;
    D_8010DDA0.unk0 |= 0x40;
    D_8010DDA0.unk0 |= 0x8000000;
    D_8010DDA0.unkC = 0xB;
    D_8010DDA0.unk4 = -0x78;
    D_8010DDA0.unk6 = -0x48;
    D_8010DDA0.unk10 = 0x3A0;
    D_8010DDA0.unk12 = 0x1E1;
    D_8010DDA0.unkE = gMiniGameRects[D_8010CDF0[1]].unk0;
    D_8010DDA0.unkF = gMiniGameRects[D_8010CDF0[1]].unk2;
    D_8010DDA0.unk8 = gMiniGameRects[D_8010CDF0[1]].unk4;
    D_8010DDA0.unkA = gMiniGameRects[D_8010CDF0[1]].unk6;
    D_8010DE60[0].unk0 |= 0x40;
    D_8010DE60[0].unk0 |= 0x8000000;
    D_8010DE60[0].unkC = 0xB;
    D_8010DE60[0].unk4 = -0x78;
    D_8010DE60[0].unk6 = -0x48;
    D_8010DE60[0].unk10 = 0x3A0;
    D_8010DE60[0].unk12 = 0x1E1;
    D_8010DE60[0].unkE = gMiniGameRects[D_8010CDF0[2]].unk0;
    D_8010DE60[0].unkF = gMiniGameRects[D_8010CDF0[2]].unk2;
    D_8010DE60[0].unk8 = gMiniGameRects[D_8010CDF0[2]].unk4;
    D_8010DE60[0].unkA = gMiniGameRects[D_8010CDF0[2]].unk6;

    D_8010DE18[0].unk0 |= 0x40;
    D_8010DE18[0].unk0 |= 0x8000000;
    D_8010DE18[0].unkC = 0x1C;
    D_8010DE18[0].unkE = 0xF0;
    D_8010DE18[0].unkF = SG_V0;
    D_8010DE18[0].unk10 = 0x380;
    D_8010DE18[0].unk12 = 0x1E4;
    D_8010DE18[0].unk8 = 0x10;
    D_8010DE18[0].unkA = 0x10;
    D_8010DE18[0].unk4 = SG_X0;
    D_8010DE18[0].unk6 = SG_Y0;
    D_8010DE18[1].unk0 |= 0x40;
    D_8010DE18[1].unk0 |= 0x8000000;
    D_8010DE18[1].unkC = 0x1C;
    D_8010DE18[1].unkE = 0xF0;
    D_8010DE18[1].unkF = SG_V1;
    D_8010DE18[1].unk10 = 0x380;
    D_8010DE18[1].unk12 = 0x1E4;
    D_8010DE18[1].unk8 = 0x10;
    D_8010DE18[1].unkA = 0x10;
    D_8010DE18[1].unk4 = SG_X1;
    D_8010DE18[1].unk6 = SG_Y1;
}

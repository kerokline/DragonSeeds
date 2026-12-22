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
extern Unk24 D_8010DEA8[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DF18[];
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DE18[];
extern Unk24 D_8010DB78[];
extern Unk24 gMiniGameRoundSprite;
extern Unk24 D_8010DFA8[];
extern UnkAE40 gMiniGame;
extern Unk8 gCandleRects[];
extern Unk8 gMiniGameRects[];
extern u16 D_8010CEC8[];
extern u16 D_8010CEF8[];
extern u16 D_8010CF28[];
extern u16 D_8010CDFC[];

/* The two marker sprites have other places and another texture row on JP. */
#ifdef VERSION_JP
#define MG_X0 -0x68
#define MG_Y0 0x44
#define MG_V1 0xB0
#define MG_Y1 0x34
#else
#define MG_X0 -0x48
#define MG_Y0 0x36
#define MG_V1 0xD0
#define MG_Y1 0x36
#endif

/* US 0x800D9680 */
void MuscleGame_Init(void) {
    s16 i = 0;
    s32 f1, f2;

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
    D_8010DDF0.unkC = 0xA;
    D_8010DDF0.unk4 = -0x28;
    D_8010DDF0.unk6 = 0;
    D_8010DDF0.unk0 |= 0x40;
    D_8010DDF0.unk0 |= 0x8000000;
    D_8010DDF0.unkE = gCandleRects[11].unk0;
    D_8010DDF0.unkF = gCandleRects[11].unk2 + 0xA0;
    D_8010DDF0.unk8 = gCandleRects[11].unk4;
    D_8010DDF0.unkA = gCandleRects[11].unk6;
    D_8010DDF0.unk10 = 0x3A0;
    D_8010DDF0.unk12 = 0x1E8;
    D_8010DDF0.unk1E = 0x1000;
    D_8010DDF0.unk1C = 0x1000;
    D_8010DDF0.unk20 = 0;
    D_8010DEA8[0].unkC = 0xA;
    D_8010DEA8[0].unk4 = -0x20;
    D_8010DEA8[0].unk6 = -0x30;
    D_8010DEA8[0].unk0 |= 0x40;
    D_8010DEA8[0].unk0 |= 0x8000000;
    D_8010DEA8[0].unkE = gCandleRects[8].unk0;
    D_8010DEA8[0].unkF = gCandleRects[8].unk2 + 0xA0;
    D_8010DEA8[0].unk8 = gCandleRects[8].unk4;
    D_8010DEA8[0].unkA = gCandleRects[8].unk6;
    D_8010DEA8[0].unk10 = 0x3A0;
    D_8010DEA8[0].unk12 = 0x1E7;
    D_8010DEA8[0].unk1E = 0x1000;
    D_8010DEA8[0].unk1C = 0x1000;
    D_8010DEA8[0].unk20 = 0;
    D_8010DE60[0].unkC = 0xA;
    D_8010DE60[0].unk4 = 0;
    D_8010DE60[0].unk6 = -0x38;
    D_8010DE60[0].unk0 |= 0x40;
    D_8010DE60[0].unk0 |= 0x8000000;
    D_8010DE60[0].unkE = gCandleRects[9].unk0;
    D_8010DE60[0].unkF = gCandleRects[9].unk2 + 0xA0;
    D_8010DE60[0].unk8 = gCandleRects[9].unk4;
    D_8010DE60[0].unkA = gCandleRects[9].unk6;
    D_8010DE60[0].unk10 = 0x3A0;
    D_8010DE60[0].unk12 = 0x1E7;
    D_8010DE60[0].unk1E = 0x1000;
    D_8010DE60[0].unk1C = 0x1000;
    D_8010DE60[0].unk20 = 0;
    D_8010DF18[0].unkC = 0xA;
    D_8010DF18[0].unk4 = 0x20;
    D_8010DF18[0].unk6 = -0x30;
    D_8010DF18[0].unk0 |= 0x40;
    D_8010DF18[0].unk0 |= 0x8000000;
    D_8010DF18[0].unkE = gCandleRects[10].unk0;
    D_8010DF18[0].unkF = gCandleRects[10].unk2 + 0xA0;
    D_8010DF18[0].unk8 = gCandleRects[10].unk4;
    D_8010DF18[0].unkA = gCandleRects[10].unk6;
    D_8010DF18[0].unk10 = 0x3A0;
    D_8010DF18[0].unk12 = 0x1E7;
    D_8010DF18[0].unk1E = 0x1000;
    D_8010DF18[0].unk1C = 0x1000;
    D_8010DF18[0].unk20 = 0;
    D_8010DC50[2].unkC = 0xA;
    D_8010DC50[2].unk0 |= 0x40;
    D_8010DC50[2].unk0 |= 0x8000000;
    D_8010DC50[2].unk0 |= 0x40000000;
    D_8010DC50[2].unk4 = 0x18;
    D_8010DC50[2].unk6 = -0x48;
    D_8010DC50[2].unkE = gCandleRects[D_8010CEC8[(u32)gMiniGame.unk8 % 24]].unk0;
    D_8010DC50[2].unkF = gCandleRects[D_8010CEC8[(u32)gMiniGame.unk8 % 24]].unk2 + 0xA0;
    D_8010DC50[2].unk8 = gCandleRects[D_8010CEC8[(u32)gMiniGame.unk8 % 24]].unk4;
    D_8010DC50[2].unkA = gCandleRects[D_8010CEC8[(u32)gMiniGame.unk8 % 24]].unk6;
    D_8010DC50[2].unk10 = 0x3A0;
    D_8010DC50[2].unk12 = 0x1E6;
    D_8010DC50[2].unk1E = 0x1000;
    D_8010DC50[2].unk1C = 0x1000;
    D_8010DC50[2].unk20 = 0;
    D_8010DC50[1].unkC = 0xA;
    D_8010DC50[1].unk0 |= 0x40;
    D_8010DC50[1].unk0 |= 0x8000000;
    D_8010DC50[1].unk0 |= 0x40000000;
    D_8010DC50[1].unk4 = -8;
    D_8010DC50[1].unk6 = -0x50;
    D_8010DC50[1].unkE = gCandleRects[D_8010CEF8[(u32)gMiniGame.unk8 % 24]].unk0;
    D_8010DC50[1].unkF = gCandleRects[D_8010CEF8[(u32)gMiniGame.unk8 % 24]].unk2 + 0xA0;
    D_8010DC50[1].unk8 = gCandleRects[D_8010CEF8[(u32)gMiniGame.unk8 % 24]].unk4;
    D_8010DC50[1].unkA = gCandleRects[D_8010CEF8[(u32)gMiniGame.unk8 % 24]].unk6;
    D_8010DC50[1].unk10 = 0x3A0;
    D_8010DC50[1].unk12 = 0x1E6;
    D_8010DC50[1].unk1E = 0x1000;
    D_8010DC50[1].unk1C = 0x1000;
    D_8010DC50[1].unk20 = 0;
    D_8010DC50[0].unk0 |= 0x40;
    D_8010DC50[0].unk0 |= 0x8000000;
    D_8010DC50[0].unk0 |= 0x40000000;
    D_8010DC50[0].unkC = 0xA;
    D_8010DC50[0].unk4 = -0x28;
    D_8010DC50[0].unk6 = -0x48;
    D_8010DC50[0].unkE = gCandleRects[D_8010CF28[(u32)gMiniGame.unk8 % 24]].unk0;
    D_8010DC50[0].unkF = gCandleRects[D_8010CF28[(u32)gMiniGame.unk8 % 24]].unk2 + 0xA0;
    D_8010DC50[0].unk8 = gCandleRects[D_8010CF28[(u32)gMiniGame.unk8 % 24]].unk4;
    D_8010DC50[0].unkA = gCandleRects[D_8010CF28[(u32)gMiniGame.unk8 % 24]].unk6;
    D_8010DC50[0].unk10 = 0x3A0;
    D_8010DC50[0].unk12 = 0x1E6;
    D_8010DC50[0].unk1E = 0x1000;
    D_8010DC50[0].unk1C = 0x1000;
    D_8010DC50[0].unk20 = 0;
    D_8010DE18[1].unk0 |= 0x40;
    D_8010DE18[1].unk0 |= 0x8000000;
    D_8010DE18[1].unkC = 0x1C;
    D_8010DE18[1].unkE = 0xF0;
    D_8010DE18[1].unkF = MG_V1;
    D_8010DE18[1].unk10 = 0x380;
    D_8010DE18[1].unk12 = 0x1E4;
    D_8010DE18[1].unk8 = 0x10;
    D_8010DE18[1].unkA = 0x10;
    D_8010DE18[1].unk4 = -0x98;
    D_8010DE18[1].unk6 = MG_Y1;
    D_8010DE18[0].unk0 |= 0x40;
    D_8010DE18[0].unk0 |= 0x8000000;
    D_8010DE18[0].unkC = 0x1C;
    D_8010DE18[0].unkE = 0xF0;
    D_8010DE18[0].unkF = 0xB0;
    D_8010DE18[0].unk10 = 0x380;
    D_8010DE18[0].unk12 = 0x1E4;
    D_8010DE18[0].unk8 = 0x10;
    D_8010DE18[0].unkA = 0x10;
    D_8010DE18[0].unk4 = MG_X0;
    D_8010DE18[0].unk6 = MG_Y0;
    D_8010DB78[0].unk0 = 0x50000000;
    D_8010DB78[0].unkC = 0xC;
    D_8010DB78[0].unk8 = 0x100;
    D_8010DB78[0].unkA = 0x90;
    D_8010DB78[0].unkF = 0;
    D_8010DB78[0].unkE = 0;
    D_8010DB78[0].unk10 = 0x2C0;
    D_8010DB78[0].unk12 = 0x1FF;
    D_8010DB78[0].unk4 = -0xA0;
    D_8010DB78[0].unk6 = 0x78;
    D_8010DB78[1].unk0 = 0x50000000;
    D_8010DB78[1].unkC = 0x1A;
    D_8010DB78[1].unk8 = 0x40;
    D_8010DB78[1].unkA = 0x90;
    D_8010DB78[1].unkE = 0;
    D_8010DB78[1].unkF = 0;
    D_8010DB78[1].unk10 = 0x2C0;
    D_8010DB78[1].unk12 = 0x1FF;
    D_8010DB78[1].unk4 = 0x60;
    D_8010DB78[1].unk6 = 0x78;
    D_8010DB78[1].unk14 = D_8010DB78[1].unk15 = D_8010DB78[1].unk16 = 0x40;
    D_8010DB78[0].unk14 = D_8010DB78[0].unk15 = D_8010DB78[0].unk16 = 0x40;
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
    D_8010DFA8[0].unk0 |= 0x40;
    D_8010DFA8[0].unk0 |= 0x8000000;
    D_8010DFA8[0].unkC = 0xB;
    D_8010DFA8[0].unk4 = -0x60;
    D_8010DFA8[0].unk6 = -0x18;
    D_8010DFA8[0].unk10 = 0x3A0;
    D_8010DFA8[0].unk12 = 0x1E2;
    D_8010DFA8[0].unkE = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk0;
    D_8010DFA8[0].unkF = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk2;
    D_8010DFA8[0].unk8 = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk4;
    D_8010DFA8[0].unkA = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk6;
    D_8010DFA8[1].unk0 |= 0x40;
    D_8010DFA8[1].unk0 |= 0x8000000;
    D_8010DFA8[1].unkC = 0xB;
    D_8010DFA8[1].unk4 = -0x48;
    D_8010DFA8[1].unk6 = -0x18;
    D_8010DFA8[1].unk10 = 0x3A0;
    D_8010DFA8[1].unk12 = 0x1E2;
    D_8010DFA8[1].unkE = gMiniGameRects[18].unk0;
    D_8010DFA8[1].unkF = gMiniGameRects[18].unk2;
    D_8010DFA8[1].unk8 = gMiniGameRects[18].unk4;
    D_8010DFA8[1].unkA = gMiniGameRects[18].unk6;
}

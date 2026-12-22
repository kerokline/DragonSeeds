#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

extern Sprite gPrologueSprites[];
extern s32 D_800C274C;
extern s16 gPrologueRowY[];
extern s16 gPrologueRowLight[];
extern s32 gPrologueScroll;
extern S20 gOt3[];
extern s16 D_800972FC;
void Prologue_InitSprite(Sprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(Sprite *, S20 *, s32);

#ifdef VERSION_JP
#define TOP_Y 0x19
#define HOLD_FRAMES 0x40
#else
#define TOP_Y 0x39
#define HOLD_FRAMES 0x80
#endif

/* US 0x800A7648 (JOB/DM.X) */
s32 Prologue_ScrollText(u16 (*arg0)[2], s32 arg1) {
    s16 i;

    if (arg1 == 0 || gPrologueRowY[3] - (gPrologueScroll >> 4) >= TOP_Y) {
        D_800C274C = 0;
        gPrologueScroll += 9;
    } else {
        D_800C274C++;
    }
    for (i = 0; arg0[i][0] + arg0[i][1] != 0; i++) {
        Prologue_InitSprite(gPrologueSprites, 0x50000000, arg0[i][0], 0, arg0[i][1] * 24, 0x3B0, 0x1E0);
        gPrologueSprites[0].unk8 = 0x100;
        gPrologueSprites[0].unkA = 0x18;
        gPrologueSprites[0].unk4 = -0x80;
        gPrologueSprites[0].unk6 = gPrologueRowY[i] - (gPrologueScroll >> 4);
        if (gPrologueRowY[i] - (gPrologueScroll >> 4) < -16 && gPrologueRowLight[i] != 0 && arg1 == 0) {
            gPrologueRowLight[i] -= 2;
        } else if (gPrologueRowY[i] - (gPrologueScroll >> 4) < 0x30 && gPrologueRowLight[i] < 0xFE) {
            gPrologueRowLight[i] += 2;
        }
        gPrologueSprites[0].unk14 = gPrologueSprites[0].unk15 = gPrologueSprites[0].unk16 = gPrologueRowLight[i];
        if ((u16)(gPrologueSprites[0].unk6 + 0x77) < 0xEF && arg0[i][0] != 0) {
            GsSortFastSprite(gPrologueSprites, &gOt3[D_800972FC], 0);
        }
    }
    if (gPrologueSprites[0].unk6 < -0x57 || D_800C274C > HOLD_FRAMES) {
        return 1;
    }
    return 0;
}

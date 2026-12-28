#include "dm.h"
#include "smooth.h"

void Prologue_InitSprite(PrologueSprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(PrologueSprite *, GsOT *, s32);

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
        gPrologueHoldFrames = 0;
        gPrologueScroll += 9;
    } else {
        gPrologueHoldFrames++;
    }
    SMOOTH_PLACE(2000, 0, gPrologueScroll);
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
            SMOOTH_SPRITE(gPrologueSprites, i, 0);
            SMOOTH_FINE(0, -((gPrologueScroll & 15) << 8));
            GsSortFastSprite(gPrologueSprites, &gOt3[gActiveBuffer], 0);
        }
    }
    if (gPrologueSprites[0].unk6 < -0x57 || gPrologueHoldFrames > HOLD_FRAMES) {
        return 1;
    }
    return 0;
}

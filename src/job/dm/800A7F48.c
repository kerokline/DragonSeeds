#include "dm.h"
#include "smooth.h"

void Prologue_InitSprite(PrologueSprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(PrologueSprite *, GsOT *, s32);

/* US 0x800A7F48 (JOB/DM.X) */
s32 Prologue_DrawPicture4(s32 arg0) {
    s16 i;

    SMOOTH_PLACE(2004, 0, 0);
    for (i = 0; i < 2; i++) {
        Prologue_InitSprite(&gPrologueSprites[1], 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        gPrologueSprites[1].unk8 = 0x100 - i * 192;
        gPrologueSprites[1].unk4 = i * 256 - 0xA0;
        gPrologueSprites[1].unk6 = -0x78;
        if (arg0 != 0) {
            if (gPrologueSprites[1].unkA > 16) {
                gPrologueSprites[1].unkA--;
                gPrologueSprites[1].unkF = -gPrologueSprites[1].unkA;
            } else {
                gPrologueSprites[1].unkA = 16;
                gPrologueSprites[1].unkF = 0xF0;
            }
        } else if (gPrologueSprites[1].unkA == 16) {
            gPrologueSprites[1].unkF = 0xF0;
        }
        SMOOTH_PAN(&gPrologueSprites[1], i, 0);
        GsSortFastSprite(&gPrologueSprites[1], &gOt3[gActiveBuffer], 1);
        Prologue_InitSprite(&gPrologueSprites[2], 0x1000000, i * 2 + 0x18, 0, 0, 0x2C0, 0x1F1);
        gPrologueSprites[2].unk8 = 0x100 - i * 192;
        gPrologueSprites[2].unk4 = i * 256 - 0xA0;
        if (arg0 != 0) {
            if (gPrologueSprites[2].unkA < 0xF0) {
                gPrologueSprites[2].unkA++;
                gPrologueSprites[2].unk6--;
            }
        }
        SMOOTH_PAN(&gPrologueSprites[2], 2 + i, 0);
        GsSortFastSprite(&gPrologueSprites[2], &gOt3[gActiveBuffer], 1);
    }
    return gPrologueSprites[2].unkA == 0xF0;
}

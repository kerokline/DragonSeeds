#include "dm.h"

void Prologue_InitSprite(PrologueSprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(PrologueSprite *, GsOT *, s32);

/* US 0x800A7E44 (JOB/DM.X) */
void Prologue_DrawPicture3(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        Prologue_InitSprite(&gPrologueSprites[1], 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        gPrologueSprites[1].unkA = 0xF0;
        gPrologueSprites[1].unk8 = 0x100 - i * 192;
        gPrologueSprites[1].unk4 = i * 256 - 0xA0;
        gPrologueSprites[1].unk6 = -0x78;
        GsSortFastSprite(&gPrologueSprites[1], &gOt3[gActiveBuffer], 1);
    }
}

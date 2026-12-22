#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 sub[1];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} S2758;

typedef struct {
    s32 unk0[5];
} S20;

extern S2758 gPrologueSprites;
extern S20 gOt3[];
extern s16 D_800972FC;
void Prologue_InitSprite(void *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(void *, S20 *, s32);

/* US 0x800A7E44 (JOB/DM.X) */
void Prologue_DrawPicture3(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        Prologue_InitSprite(gPrologueSprites.sub, 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        gPrologueSprites.unk2E = 0xF0;
        gPrologueSprites.unk2C = 0x100 - i * 192;
        gPrologueSprites.unk28 = i * 256 - 0xA0;
        gPrologueSprites.unk2A = -0x78;
        GsSortFastSprite(gPrologueSprites.sub, &gOt3[D_800972FC], 1);
    }
}

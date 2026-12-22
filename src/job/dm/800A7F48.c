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
    u8 pad0[0x24];
    Sprite a;
    Sprite b;
} S2758;

typedef struct {
    s32 unk0[5];
} S20;

extern S2758 gPrologueSprites;
extern S20 gOt3[];
extern s16 D_800972FC;
void Prologue_InitSprite(Sprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(Sprite *, S20 *, s32);

/* US 0x800A7F48 (JOB/DM.X) */
s32 Prologue_DrawPicture4(s32 arg0) {
    s16 i;

    for (i = 0; i < 2; i++) {
        Prologue_InitSprite(&gPrologueSprites.a, 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        gPrologueSprites.a.unk8 = 0x100 - i * 192;
        gPrologueSprites.a.unk4 = i * 256 - 0xA0;
        gPrologueSprites.a.unk6 = -0x78;
        if (arg0 != 0) {
            if (gPrologueSprites.a.unkA > 16) {
                gPrologueSprites.a.unkA--;
                gPrologueSprites.a.unkF = -gPrologueSprites.a.unkA;
            } else {
                gPrologueSprites.a.unkA = 16;
                gPrologueSprites.a.unkF = 0xF0;
            }
        } else if (gPrologueSprites.a.unkA == 16) {
            gPrologueSprites.a.unkF = 0xF0;
        }
        GsSortFastSprite(&gPrologueSprites.a, &gOt3[D_800972FC], 1);
        Prologue_InitSprite(&gPrologueSprites.b, 0x1000000, i * 2 + 0x18, 0, 0, 0x2C0, 0x1F1);
        gPrologueSprites.b.unk8 = 0x100 - i * 192;
        gPrologueSprites.b.unk4 = i * 256 - 0xA0;
        if (arg0 != 0) {
            if (gPrologueSprites.b.unkA < 0xF0) {
                gPrologueSprites.b.unkA++;
                gPrologueSprites.b.unk6--;
            }
        }
        GsSortFastSprite(&gPrologueSprites.b, &gOt3[D_800972FC], 1);
    }
    return gPrologueSprites.b.unkA == 0xF0;
}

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
extern S20 gOt3[];
extern s16 D_800972FC;
void Prologue_InitSprite(Sprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(Sprite *, S20 *, s32);

extern s16 D_800C280C;
extern s16 D_800C280E;
extern s32 D_800C2870;
void GsSortSprite(Sprite *, S20 *, s32);

/* US 0x800A78F8 (JOB/DM.X) */
s32 Prologue_DrawPicture1(s32 arg0) {
    s16 i;
    s16 j;
    s16 v;
    s16 done;

    Prologue_InitSprite(&gPrologueSprites[1], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
#ifndef VERSION_JP
    gPrologueSprites[1].unk14 = gPrologueSprites[1].unk15 = gPrologueSprites[1].unk16 = 0x80;
#endif
    v = D_800C280E;
    gPrologueSprites[1].unk8 = 0x80;
    gPrologueSprites[1].unkA = 0xE8;
    gPrologueSprites[1].unk4 = -0xA0;
    gPrologueSprites[1].unk6 = 8;
    gPrologueSprites[1].unk1C = gPrologueSprites[1].unk1E = v;
    if (arg0 != 0) {
        if (v < 0x1000) {
            v += 8;
            done = v == 0x1000;
            gPrologueSprites[1].unk1C = v;
            gPrologueSprites[1].unk1E = v;
            D_800C280E = v;
        } else {
            done = 1;
        }
    } else {
        done = 1;
        gPrologueSprites[1].unk1C = 0x1000;
        gPrologueSprites[1].unk1E = 0x1000;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            gPrologueSprites[1].unkC = j + (0x19 - i * 2);
            gPrologueSprites[1].unk4 = ((j - i * 2) * (gPrologueSprites[1].unk1C << 7)) / 4096 + i * (1 - j);
            GsSortSprite(&gPrologueSprites[1], &gOt3[D_800972FC], 1);
        }
    }
    for (i = 0; i < 2; i++) {
        Prologue_InitSprite(&gPrologueSprites[1], 0x61000000 - i * 0x60000000, 0x15, 0, (1 - i) * 120, 0x2C0, 0x1F1 - i);
#ifndef VERSION_JP
        gPrologueSprites[1].unk14 = gPrologueSprites[1].unk15 = gPrologueSprites[1].unk16 = 0x80;
#endif
        gPrologueSprites[1].unk8 = 0xA0 - i * 16;
        gPrologueSprites[1].unkA = 0x78;
        gPrologueSprites[1].unk4 = i * 8 - 0x50;
        if (arg0 != 0) {
            if (D_800C280C - (D_800C2870 >> 2) < -0x57) {
                gPrologueSprites[1].unk6 = D_800C280C - (D_800C2870 >> 2);
            } else {
                D_800C2870++;
                gPrologueSprites[1].unk6 = D_800C280C - (D_800C2870 >> 2);
                if (i != 0 && done != 0) {
                    done = 0;
                }
            }
        } else {
            gPrologueSprites[1].unk6 = -0x58;
        }
        if (i == 0) {
            gPrologueSprites[1].unk6 = -0x38;
        }
        GsSortFastSprite(&gPrologueSprites[1], &gOt3[D_800972FC], 1);
    }
    return done;
}

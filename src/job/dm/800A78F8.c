#include "dm.h"
#include "smooth.h"

void Prologue_InitSprite(PrologueSprite *, s32, u16, u8, u8, s16, s16);
void GsSortFastSprite(PrologueSprite *, GsOT *, s32);

void GsSortSprite(PrologueSprite *, GsOT *, s32);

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
    SMOOTH_PLACE(2001, 0, 0);
    v = gPrologueZoom;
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
            gPrologueZoom = v;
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
            SMOOTH_SCALED(&gPrologueSprites[1], i * 2 + j, 0,
                          (j - i * 2) * (gPrologueSprites[1].unk1C << 7) + i * (1 - j) * 4096);
            GsSortSprite(&gPrologueSprites[1], &gOt3[gActiveBuffer], 1);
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
            if (gPrologueFrontY - (gPrologueFrontScroll >> 2) < -0x57) {
                gPrologueSprites[1].unk6 = gPrologueFrontY - (gPrologueFrontScroll >> 2);
            } else {
                gPrologueFrontScroll++;
                gPrologueSprites[1].unk6 = gPrologueFrontY - (gPrologueFrontScroll >> 2);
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
        SMOOTH_SPRITE(&gPrologueSprites[1], 4 + i, 0);
        SMOOTH_FINE(0, i != 0 && arg0 != 0 ? -((gPrologueFrontScroll & 3) << 10) : 0);
        GsSortFastSprite(&gPrologueSprites[1], &gOt3[gActiveBuffer], 1);
    }
    return done;
}

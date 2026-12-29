#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800D5E0C */
void Breed_DrawSpecies(void) {
    s32 n;
    s32 m;

    Sprite_Init(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    D_8010DB48.w = 0x50;
    D_8010DB48.h = 0x18;
    n = gLabRoom / 2 - 1;
    D_8010DB48.x = -0x58 - n * 40;
    D_8010DB48.y = -0x58 - n * 8;
    m = gBreedSpecies & 7;
    D_8010DB48.u = (m % 3) * 80;
    D_8010DB48.v = (m / 3) * 24 - 0x78;
    WIDE_ANCHOR(WIDE_LEFT);
    GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
    WIDE_ANCHOR(WIDE_CENTER);
    if (gLabRoom == 4) {
        gPanelBox.attribute = 0x40000000;
        gPanelBox.r = gPanelBox.g = gPanelBox.b = 0;
        gPanelBox.x = -0x8C;
        gPanelBox.y = -0x60;
        gPanelBox.w = 0x68;
        gPanelBox.h = 0x18;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
        WIDE_ANCHOR(WIDE_CENTER);
    } else {
        Sprite_Init(&D_8010DB48, 0x40000000, 0x1B, 0xA0, 0xB8, 0x380, 0x1E9);
        D_8010DB48.w = 0x60;
        D_8010DB48.h = 0x18;
        D_8010DB48.x = -0x60;
        D_8010DB48.y = -0x58;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
        WIDE_ANCHOR(WIDE_CENTER);
        if (gDlgLineDone != 0 &&
            (gDlgTextDone != 0 || gDlgText != gBreedPickSpeciesText) &&
            gLabRoom == 2 && gBreedStep == 2) {
            gPanelBox.attribute = 0x40000000;
            gPanelBox.x = -0x5E;
            gPanelBox.y = -0x56;
            gPanelBox.w = 0x5C;
            gPanelBox.h = 0x14;
            gPanelBox.r = gPanelBox.g = gPanelBox.b =
                gBreedSpecies >> 4;
            WIDE_ANCHOR(WIDE_LEFT);
            SMOOTH_PULSE(5, 0);
            GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
#ifdef VERSION_JP
            if (!((gBreedSpecies >> 3) & 1)) {
                gBreedSpecies += 0x100;
                if (((gBreedSpecies >> 4) & 0xFF) == 0xF0) {
                    gBreedSpecies += 8;
                }
            } else {
                gBreedSpecies -= 0x100;
            }
#else
            if (!((gBreedSpecies >> 3) & 1)) {
                if (gPadPaused == 0) {
                    gBreedSpecies += 0x100;
                }
                if (((gBreedSpecies >> 4) & 0xFF) == 0xF0) {
                    gBreedSpecies += 8;
                }
            } else if (gPadPaused == 0) {
                gBreedSpecies -= 0x100;
            }
#endif
            if (((gBreedSpecies >> 4) & 0xFF) == 0) {
                gBreedSpecies &= 0xFF7;
            }
        }
    }
}

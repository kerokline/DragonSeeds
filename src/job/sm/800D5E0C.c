#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800D5E0C */
void Breed_DrawSpecies(void) {
    s32 n;
    s32 m;

    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    D_8010DB48.w = 0x50;
    D_8010DB48.h = 0x18;
    n = gLabRoom / 2 - 1;
    D_8010DB48.x = -0x58 - n * 40;
    D_8010DB48.y = -0x58 - n * 8;
    m = gBreedSpecies & 7;
    D_8010DB48.u = (m % 3) * 80;
    D_8010DB48.v = (m / 3) * 24 - 0x78;
    GsSortSprite(&D_8010DB48, &gOt3[D_800972FC], 0);
    if (gLabRoom == 4) {
        D_8010DAE0.attribute = 0x40000000;
        D_8010DAE0.r = D_8010DAE0.g = D_8010DAE0.b = 0;
        D_8010DAE0.x = -0x8C;
        D_8010DAE0.y = -0x60;
        D_8010DAE0.w = 0x68;
        D_8010DAE0.h = 0x18;
        GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
    } else {
        func_800D6FCC(&D_8010DB48, 0x40000000, 0x1B, 0xA0, 0xB8, 0x380, 0x1E9);
        D_8010DB48.w = 0x60;
        D_8010DB48.h = 0x18;
        D_8010DB48.x = -0x60;
        D_8010DB48.y = -0x58;
        GsSortSprite(&D_8010DB48, &gOt3[D_800972FC], 0);
        if (gDlgLineDone != 0 &&
            (gDlgTextDone != 0 || gDlgText != D_80102B6C) &&
            gLabRoom == 2 && gBreedStep == 2) {
            D_8010DAE0.attribute = 0x40000000;
            D_8010DAE0.x = -0x5E;
            D_8010DAE0.y = -0x56;
            D_8010DAE0.w = 0x5C;
            D_8010DAE0.h = 0x14;
            D_8010DAE0.r = D_8010DAE0.g = D_8010DAE0.b =
                gBreedSpecies >> 4;
            GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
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

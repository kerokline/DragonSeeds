#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

extern Unk24 D_8010DB48;
extern UnkDAE0 D_8010DAE0;
extern s32 gLabRoom;
extern s32 gBreedStep;
extern s32 gBreedSpecies;
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern u8 gDlgLineDone;
extern s32 gDlgTextDone;
extern void *gDlgText;
extern u8 D_80102B6C[];
extern s32 gPadPaused;

/* US 0x800D5E0C */
void func_800D5E0C(void) {
    s32 n;
    s32 m;

    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0, 0x380, 0x1E9);
    D_8010DB48.unk8 = 0x50;
    D_8010DB48.unkA = 0x18;
    n = gLabRoom / 2 - 1;
    D_8010DB48.unk4 = -0x58 - n * 40;
    D_8010DB48.unk6 = -0x58 - n * 8;
    m = gBreedSpecies & 7;
    D_8010DB48.unkE = (m % 3) * 80;
    D_8010DB48.unkF = (m / 3) * 24 - 0x78;
    func_80035610(&D_8010DB48, D_8008A7D8[D_800972FC], 0);
    if (gLabRoom == 4) {
        D_8010DAE0.unk0 = 0x40000000;
        D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
        D_8010DAE0.unk4 = -0x8C;
        D_8010DAE0.unk6 = -0x60;
        D_8010DAE0.unk8 = 0x68;
        D_8010DAE0.unkA = 0x18;
        func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    } else {
        func_800D6FCC(&D_8010DB48, 0x40000000, 0x1B, 0xA0, 0xB8, 0x380, 0x1E9);
        D_8010DB48.unk8 = 0x60;
        D_8010DB48.unkA = 0x18;
        D_8010DB48.unk4 = -0x60;
        D_8010DB48.unk6 = -0x58;
        func_80035610(&D_8010DB48, D_8008A7D8[D_800972FC], 0);
        if (gDlgLineDone != 0 &&
            (gDlgTextDone != 0 || gDlgText != D_80102B6C) &&
            gLabRoom == 2 && gBreedStep == 2) {
            D_8010DAE0.unk0 = 0x40000000;
            D_8010DAE0.unk4 = -0x5E;
            D_8010DAE0.unk6 = -0x56;
            D_8010DAE0.unk8 = 0x5C;
            D_8010DAE0.unkA = 0x14;
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE =
                gBreedSpecies >> 4;
            func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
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

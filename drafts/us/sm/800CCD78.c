// 4 aligned differences (sdiff), first: +0x128 retail keeps a dead lui/addiu v1 = &D_80092170 in the else-if (D_80100CDD) block and no loop; best form f4 (empty i<3 loop then p = D_80092170) leaves a 3-insn down-count loop. Everything else matches. Tried 11 loop/empty forms (cd7/f*.c).
#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);

extern s32 D_8010DAA4;
extern s32 D_8010DAA8;
extern s32 D_8010DAAC;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern Unk24 D_80092170[];
extern void *D_8010DAF0;
extern u8 D_801025A0[];
extern u8 D_80102638[];
extern u8 D_80100CDD;
extern u8 D_8010DAF4;
extern u8 D_80100BD1;
extern u8 D_80100BD2;
extern u8 D_80100BFC[];
extern s16 D_8010D38C;
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s16 D_80092270;

/* US 0x800CCD78 */
void Breed_Menu(void) {
    s32 v;
    Unk24 *p;
    s32 i;

    if (D_8010DAAC < 0 && D_8008A756 == 0) {
        D_8010DAAC &= 0x7FFFFFFF;
        D_8010DAF0 = D_801025A0;
        D_80100CDD = 0;
        D_8010DAF4 = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_80092170[3].unk1E = 0;
        D_80092170[2].unk1E = 0;
        D_8010D38C = 0;
    }
    if (D_8010D38C == 0) {
        if (gDlgTextDone != 0) {
            D_80100BD1 = func_800D360C(D_80100BFC, 3, D_80100BD2, D_8010DAF4);
            if (D_8010DAF4 < 11 && gPadPaused == 0) {
                D_8010DAF4++;
            }
            if (D_80100BD1 != 0) {
                func_800D70C4(3);
            }
        }
    } else if (D_80100CDD != 0) {
        for (i = 0; i < 3; i++) { }
        p = D_80092170;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_8008A938 & 0x40) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_80092270 == 0 &&
            D_8010D38C == 0) {
            func_8001A6DC(1);
            switch (D_80100BD2) {
            case 0:
                v = 0x80000002;
                D_8010DAAC = v;
                break;
            case 1:
                D_8010D38C = 1;
                D_8010DAF0 = D_80102638;
                D_80100CDD = 0;
                break;
            case 2:
                v = 0x80000007;
                D_8010DAAC = v;
                break;
            }
        }
    } else if (D_8008A938 & 0x10) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D38C == 0) {
            func_8001A6DC(4);
            D_8010D38C = 1;
            D_8010DAF0 = D_80102638;
            D_80100CDD = 0;
        }
    } else if (D_8008A938 & 0x80) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D38C != 0) {
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            D_8010DAA4 = 0x80000001;
            D_8010DAA8 = 0x80000002;
            D_80100BD2 = 0;
        }
    } else if (D_8008A940 & 0x1000) {
        if (gDlgTextDone != 0 && D_8010D38C == 0) {
            func_8001A6DC(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (D_8008A940 & 0x4000) {
        if (gDlgTextDone != 0 && D_8010D38C == 0) {
            func_8001A6DC(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
}

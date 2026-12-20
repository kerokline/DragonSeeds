#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

typedef struct {
    u8 unk0[0x24];
} GsSPRITE;

typedef struct {
    u8 unk0[0x14];
} GsOT;

s32 func_80016A98(s32 arg0);
void func_800168F4(u8 *arg0, s32 arg1);
void func_8001AE4C(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);
void func_80035610(GsSPRITE *sp, GsOT *ot, s32 pri);
extern u8 D_800100CC[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern SPair gStoryState;
extern GsSPRITE D_80092290[];
extern GsOT D_8008A7D8[];
extern s16 D_800972FC;

/* US 0x80014E6C */
void Load_O1(void) {
    s32 i;

    if (gStoryState.unk2 != 0) {
        func_8001AE4C(8, 2, 0x1C0, 0, 0x02000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(9, 2, 0x2C0, 0, 0x02000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        if (func_80016A98(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this flag. */
#endif
        func_800168F4(D_800100CC, D_80010140);
        gStoryState.unk2 = 0;
    }
    if (func_80016A98(1) == 0) {
        *(s32 *)&gStoryState = 0x10005;
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], &D_8008A7D8[D_800972FC], 1);
    }
}

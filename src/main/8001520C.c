#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 func_80016A98(s32 arg0);
void func_800168F4(u8 *arg0, s32 arg1);
extern u8 D_80010100[];
extern s32 D_80010140;
extern s32 D_8008A948;
extern SPair D_8008A94C;

/* US 0x8001520C */
void func_8001520C(void) {
    if (D_8008A94C.unk2 != 0) {
        if (func_80016A98(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        D_8008A948 = 3; /* JP does not set this. */
#endif
        func_800168F4(D_80010100, D_80010140);
        D_8008A94C.unk2 = 0;
    }
    if (func_80016A98(1) == 0) {
        *(s32 *)&D_8008A94C = 0x10002;
    }
}

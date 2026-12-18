#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 func_80016A98(s32 arg0);
void func_800168F4(u8 *arg0, s32 arg1);
extern u8 D_800100F4[];
extern s32 D_80010140;
extern s32 D_8008A948;
extern SPair D_8008A988;

/* US 0x80015188 */
void func_80015188(void) {
    if (D_8008A988.unk2 != 0) {
        if (func_80016A98(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        D_8008A948 = 2; /* JP does not set this. */
#endif
        func_800168F4(D_800100F4, D_80010140);
        D_8008A988.unk2 = 0;
    }
    if (func_80016A98(1) == 0) {
        *(s32 *)&D_8008A988 = 0x10002;
    }
}

#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 func_80016A98(s32 arg0);
void func_800168F4(u8 *arg0, s32 arg1);
extern u8 D_800100C0[];
extern s32 D_80010140;
extern s32 D_8008A948;
extern SPair D_8008A950;

/* US 0x80014FE8 */
void func_80014FE8(void) {
    if (D_8008A950.unk2 != 0) {
        if (func_80016A98(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        D_8008A948 = 0; /* JP does not set this. */
#endif
        func_800168F4(D_800100C0, D_80010140);
        D_8008A950.unk2 = 0;
    }
    if (func_80016A98(1) == 0) {
        *(s32 *)&D_8008A950 = 0x10001;
    }
}

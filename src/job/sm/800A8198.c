#include "sm.h"

/* Functions in the US exe that are not named yet. */
void OptMenu_Run(s32 arg0, s32 arg1, s32 arg2);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkA778;

extern UnkA778 D_8008A778;
extern s32 gOptMenuResult;
extern Unk24 D_80092290[];
extern s16 D_800972FC;
extern u8 gOt3[][20];

/* US 0x800A8198 */
void Options_Run(void) {
    s32 i;

    if (D_8008A778.unk2 != 0) {
        OptMenu_Run(0x80000000, 0, 0);
        D_8008A778.unk2 = 0;
    }
    OptMenu_Run(1, 0, 0);
    if (gOptMenuResult == 1) {
        *(s32 *)&D_8008A778 = 0x10002;
    }
    Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
    Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], gOt3[D_800972FC], 1);
    }
}

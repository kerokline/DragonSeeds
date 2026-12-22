#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ Unk24 unk20;
} Unk931F8;

extern Unk24 gSprites[];
extern Unk931F8 gBoxes;
extern s16 D_800972FC;
extern u8 gOt0[][20];

/* US 0x800BCB48 */
void Menu_DrawYesNo(s32 arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Sprite_Set(5, 0, 0x2C0, 0x100, 0, 0xC8, 0xB0 + i * 0x18, 0x40, 0x18,
                      0, 0x70, 0x380, 0x1E9);
        func_80035610(&gSprites[5], gOt0[D_800972FC], 1);
        Sprite_Set(5, 0, 0x300, 0x100, 0, 0xD0, 0xB4 + i * 0x18, 0x30, 0x10,
                      i * 3 * 16, 0x70, 0x380, 0x1E4);
        func_80035610(&gSprites[5], gOt0[D_800972FC], 1);
        if (arg0 == i) {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, 0x14, 0xFF, 0, 0);
        } else {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, 0x14, 0, 0, 0);
        }
        gBoxes.unk20.unk6 = 0x3A + i * 0x18;
        gBoxes.unk20.unk4 = 0x2A;
        func_80035360(&gBoxes.unk20, gOt0[D_800972FC], 1);
    }
}

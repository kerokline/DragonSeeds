#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Unk8008A718;

void func_800330D0(u8 *arg0);
void func_80031460(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
extern Unk8008A718 D_8008A718;
extern u8 D_800937C4[4];
extern u8 D_8005AC40[];
extern s32 D_800884DC;

/* US 0x80019060 */
void func_80019060(void) {
    D_800937C4[1] = 0;
    D_800937C4[3] = 0;
    D_800937C4[0] = D_8008A718.unk1 * 90 / 127;
    D_800937C4[2] = D_8008A718.unk1 * 90 / 127;
    func_800330D0(D_800937C4);
    D_8005AC40[0] = 0xC8;
    func_80031460(0x1B, D_8005AC40, 0, -1);
#ifndef VERSION_JP
    D_800884DC |= 1; /* JP does not set this flag. */
#endif
}

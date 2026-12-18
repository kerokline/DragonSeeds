#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Struct_8008A790;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDB80;

void func_800372F0(s32 arg0);
void func_80037F40(Struct_8008A790 *arg0);

extern Struct_8008A790 D_8008A790;
extern s32 D_800EDB40;
extern Struct_800EDB80 D_800EDB80;

/* US 0x800C4610 */
void func_800C4610(void) {
    func_800372F0(500);
    D_8008A790.unk0 = 0;
    D_8008A790.unk4 = -2000;
    D_8008A790.unk8 = 0;
    D_8008A790.unkC = 0;
    D_8008A790.unk10 = -430;
    D_8008A790.unk14 = 0;
    D_8008A790.unk18 = 0;
    D_8008A790.unk1C = 0;
    func_80037F40(&D_8008A790);
    D_800EDB40 = 0;
    D_800EDB80.unk0 = 0;
    D_800EDB80.unk4 = 0x80;
}

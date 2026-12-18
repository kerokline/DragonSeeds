#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x2C];
} Struct_80091DF8;

void func_800C4680(s32 arg0, s32 arg1);

extern u32 D_800EDC00;
extern u32 D_800C9190[];
extern Struct_800EDBB8 D_800EDBB8[];
extern Struct_80091DF8 D_80091DF8[];
extern s32 D_8008D610[];
extern s32 D_800C8D44[];

/* US 0x800C1464 */
void func_800C1464(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_800EDC00 & D_800C9190[i]) {
            D_800EDBB8[i].unk4++;
            if (D_800EDBB8[i].unk4 >= D_800EDBB8[i].unk8) {
                if (D_800EDBB8[i].unk0 != 8) {
                    D_80091DF8[i].unk20 += D_8008D610[D_800C8D44[i]];
                    D_8008D610[D_800C8D44[i]] = 0;
                    func_800C4680(i, 0);
                } else {
                    D_800EDC00 &= ~D_800C9190[i];
                    D_800EDBB8[i].unk4 = D_800EDBB8[i].unk8 - 1;
                }
            }
        }
    }
}

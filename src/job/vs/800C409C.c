#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_8009E674;

void func_80015810(s32 arg0, s32 arg1, s32 arg2);

extern s16 D_80084342;
extern Struct_800EDBA8 D_800EDBA8[];
extern s32 D_800EDC00;
extern Struct_8009E674 D_8009E674[];

/* US 0x800C409C */
void func_800C409C(void) {
    s32 i;
    s32 x;

    if (D_80084342 != 2) {
        D_800EDBA8[1].unk0 = -1;
    }
    for (i = 0; i < 2; i++) {
        x = D_800EDBA8[i].unk0;
        if (x == -1) {
            func_80015810(i, 0, 0);
            func_80015810(i, 1, 0);
            continue;
        }
        if (!(D_800EDC00 & 0x800000)) {
            D_800EDBA8[i].unk0 = -1;
            continue;
        }
        switch (x & 0xFFFF) {
        case 0:
        case 1:
            if (!(x & 0x80000000)) {
                D_800EDBA8[i].unk4 = D_8009E674[x | 0x80000000].unk0;
                D_800EDBA8[i].unk0 = x | 0x80000000;
            }
            func_80015810(i, 0, D_8009E674[D_800EDBA8[i].unk0].unk4);
            func_80015810(i, 1, D_8009E674[D_800EDBA8[i].unk0].unk8);
            if (--D_800EDBA8[i].unk4 < 0) {
                D_800EDBA8[i].unk0 = -1;
            }
            break;
        case 2:
            if (!(x & 0x80000000)) {
                D_800EDBA8[i].unk0 = x | 0x80000000;
                D_800EDBA8[i].unk4 = 0;
                func_80015810(i, 1, 0x96);
            }
            func_80015810(i, 0, 1);
            if ((D_800EDBA8[i].unk4 & 0xFFFF) >= 11) {
                func_80015810(i, 1, 0);
            }
            if ((D_800EDBA8[i].unk4 & 0xFFFF) >= 17) {
                D_800EDBA8[i].unk0 = -1;
            }
            D_800EDBA8[i].unk4++;
            break;
        case 3:
            if (!(x & 0x80000000)) {
                D_800EDBA8[i].unk0 = x | 0x80000000;
                D_800EDBA8[i].unk4 = 0xB4;
            }
            func_80015810(i, 1, D_800EDBA8[i].unk4);
            if (!(D_800EDBA8[i].unk4 & 3)) {
                D_800EDBA8[i].unk4 ^= 0x10000;
                func_80015810(i, 0, D_800EDBA8[i].unk4 >> 16);
            }
            D_800EDBA8[i].unk4 -= 2;
            if ((s16)D_800EDBA8[i].unk4 <= 0) {
                D_800EDBA8[i].unk0 = -1;
            }
            break;
        }
    }
}

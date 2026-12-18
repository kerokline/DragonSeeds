#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x8];
} Struct_800EE5B8;

extern s32 D_800F0518;
extern s32 D_8008D660;
extern s32 D_800EDB38[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDB78;
extern s32 D_800EDB68[][2];
extern s32 D_800EE5B0;
extern s32 D_800EF888;
extern s32 D_800EDC00;
extern void (*D_800C8D28[])(void);
extern void (*D_800EE0B8)(void);
extern Struct_800EEDF8 D_800EEDF8[];

/* US 0x800BB5A0 */
void func_800BB5A0(void) {
    s32 n;
    s32 i;

    if (D_800F0518 < 0) {
        D_8008D660 = 0;
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDB38[0] = -1;
        D_800EDB38[1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
    }
    D_800EDB78 = 0;
    if (D_800EDB68[0][0] == -1) {
        D_800EDB78 = 1;
    }
    D_800EE5B0 = 0;
    D_800EF888 = 1;
    D_800EDC00 &= ~1;
    D_800EDC00 &= ~2;
    n = D_800EDB68[D_800EE5B0][D_800EDB78];
    if (D_800EDB68[D_800EF888][D_800EDB78] < n) {
        n = D_800EDB68[D_800EF888][D_800EDB78];
        D_800EE5B0 = 1;
        D_800EF888 = 0;
    }
    D_800EDC00 &= ~0x600;
    D_800EDC00 &= ~0x600000;
    D_800EE0B8 = D_800C8D28[n];
    D_800EE0B8();
    n = D_800EDB68[D_800EF888][D_800EDB78];
    D_800EE5B0 = D_800EF888;
    D_800EF888 ^= 1;
    D_800EE0B8 = D_800C8D28[n];
    D_800EE0B8();
    D_800F0518 = 0x80000005;
    for (i = 0; i < 2; i++) {
        if (D_800EEDF8[i].unk14 > 50) {
            D_800EEDF8[i].unk14 = 50;
        }
        if (D_800EEDF8[i].unk14 < -50) {
            D_800EEDF8[i].unk14 = -50;
        }
    }
}

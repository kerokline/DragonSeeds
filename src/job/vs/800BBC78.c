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
    s32 unk20;
} Struct_800EEDF8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[5];
} Struct_800EE5B8;

s32 func_80049D70(void);

extern s32 D_8008D618;
extern s16 D_800EEE48[];
extern s32 D_800EE5B0;
extern s32 D_800EF888;
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDB78;
extern s32 D_800EDB68[][2];
extern s32 D_800EDB58;
extern s32 D_800EDC00;
extern s32 D_800C7968[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s32 D_800EDB38[];

/* US 0x800BBC78 */
void func_800BBC78(void) {
    s32 v;
    s32 t;
    s32 r;
    s32 a;
    s32 b;
    s32 c;

    if (D_800EE5B8[D_800EE5B0].unk4 <= 0) {
        return;
    }
    if (D_800EDB68[D_800EF888][D_800EDB78] == 3 && D_8008D618 == 0 &&
        !(D_800EDC00 & D_800C7968[D_800EE5B0])) {
        return;
    }
    v = (((func_80049D70() & 0xFF) * 11) >> 8) - 5;
    v += D_800EEDF8[D_800EE5B0].unk14;
    switch (D_800EE5B8[D_800EE5B0].unk0) {
        case 0:
            a = D_800EE5B8[D_800EF888].unk0;
            if (a == 1) {
                v -= 10;
            }
            if (a == 2) {
                v += 10;
            }
            break;
        case 1:
            b = D_800EE5B8[D_800EF888].unk0;
            if (b == 2) {
                v -= 10;
            }
            if (b == 0) {
                v += 10;
            }
            break;
        case 2:
            c = D_800EE5B8[D_800EF888].unk0;
            if (c == 0) {
                v -= 10;
            }
            if (c == 1) {
                v += 10;
            }
            break;
    }
    t = D_800EE5B8[D_800EE5B0].unk8 * (v + 100) / 100;
    D_800EDB38[D_800EF888] = t;
    if (D_800EDB68[D_800EF888][D_800EDB78] == 5) {
        return;
    }
    D_800EEDF8[D_800EE5B0].unk10++;
    if (D_800EEE48[D_800EE5B0] == 1 || D_800EEE48[D_800EF888] == 2) {
        return;
    }
    r = (func_80049D70() & 0xFF) * 100;
    t = r >> 8;
    if (D_800EEE48[D_800EE5B0] == 2 || D_800EEE48[D_800EF888] == 1) {
        t = r >> 9;
    }
    if (D_800EE5B8[D_800EF888].unk1C >= t) {
        D_800EDB58 = 0x40000000;
        D_800EDC00 |= D_800C7968[D_800EF888];
        if ((D_800EDC00 & D_800C7968[D_800EE5B0]) && D_800EDB68[D_800EF888][D_800EDB78] == 3) {
            D_800EDB38[D_800EF888] = -1;
            D_800EEDF8[D_800EE5B0].unk10--;
        }
    }
}

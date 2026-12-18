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
    s32 unk0[7];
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
extern s32 D_800C8D54[];
extern s32 D_800EDB38[];

/* US 0x800BB920 */
void func_800BB920(void) {
    s32 r;
    s32 t;
    s32 v;

    if (D_8008D618 == 0) {
        if (D_800EEE48[D_800EE5B0] != 1 && D_800EEE48[D_800EF888] != 2) {
            r = (func_80049D70() & 0xFF) * 100;
            t = r >> 8;
            if (D_800EEE48[D_800EE5B0] == 2 || D_800EEE48[D_800EF888] == 1) {
                t = r >> 9;
            }
            if (D_800EE5B8[D_800EF888].unk1C >= t &&
                D_800EDB68[D_800EF888][D_800EDB78] != 3) {
                D_800EDB58 = 0x40000000;
                D_800EDC00 |= D_800C7968[D_800EF888];
                D_800EEDF8[D_800EE5B0].unk14 -= 5;
            }
        }
        v = (((func_80049D70() & 0xFF) * 21) >> 8) - 10;
        v += D_800EEDF8[D_800EE5B0].unk14;
        t = (u32)((func_80049D70() & 0xFF) * 25) >> 6;
        if (t < D_800EE5B8[D_800EE5B0].unk28 &&
            !(D_800EDC00 & D_800C7968[D_800EF888])) {
            v += 50;
            D_800EDC00 |= D_800C8D54[D_800EE5B0];
        }
        t = D_800EE5B8[D_800EE5B0].unk24 * (v + 100) / 100;
        D_800EDB38[D_800EF888] = t;
        D_800EEDF8[D_800EE5B0].unkC++;
    } else {
        D_800EEDF8[D_800EF888].unk18++;
        D_800EEDF8[D_800EE5B0].unk14 -= 5;
    }
}

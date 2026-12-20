/* about 25 insns (script 50), all register choice: D_800EDBFC reload lands in a1 (retail a0) in the 0x2F, 0x3F and 0x49 blocks; (D_800C91E8 + 15)[D] does not keep the 0x3C offset in lw. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    s32 unk2C;
    u8 pad30[0x10];
} Struct_800EE5B8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

void func_800C1184(s32 arg0);

extern s32 D_800EDBFC;
extern s16 D_800EDB7C[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s16 D_800EC0FC[];
extern s16 D_800EC0C8[][2];
extern s32 D_800EDB68[][2];
extern s32 D_800EDB78;
extern s16 D_800EB870[];
extern s32 D_800EF890[];
extern s32 D_800C91E8[];
extern s32 D_800EDB1C;
extern s32 D_800EDB18;
extern s32 D_800EDB5C;
extern s32 D_800EDC00;
extern s32 D_800C7968[];
extern Struct_800EDBA8 D_800EDBA8[];

/* US 0x800C3608 */
void func_800C3608(void) {
    s32 m;
    s32 o;
    s16 v;

    if (D_800EDB7C[D_800EDBFC] & 0x8000) {
        D_800EDB7C[D_800EDBFC] &= 0x7FFF;
        m = D_800EE5B8[D_800EDBFC].unk0;
        D_800EC0FC[D_800EDBFC] = 0;
        D_800EC0C8[m][D_800EDBFC] = 1;
        if (D_800EDB68[D_800EDBFC ^ 1][D_800EDB78] == 5) {
            if (D_800EE5B8[D_800EDBFC ^ 1].unk2C > 0) {
                D_800EC0C8[m][D_800EDBFC] = 2;
            } else {
                D_800EC0C8[m][D_800EDBFC] = 4;
            }
        }
        if (D_800EE5B8[D_800EDBFC].unk4 <= 0) {
            D_800EC0C8[m][D_800EDBFC] = 3;
        }
        D_800EB870[D_800EDBFC] = 0;
        D_800EF890[D_800EDBFC] = D_800C91E8[D_800EDBFC];
    }
    if (D_800EC0FC[D_800EDBFC] == 0xD) {
        D_800EDB1C = 0;
        D_800EDB18 = 0x10;
    }
    if (D_800EC0FC[D_800EDBFC] == 0x11) {
        func_800C1184(1);
    }
    if (D_800EC0FC[D_800EDBFC] == 0x23) {
        if (D_800EE5B8[D_800EDBFC].unk4 > 0) {
            D_800EE5B8[D_800EDBFC].unk4--;
            D_800EF890[D_800EDBFC] = D_800C91E8[(D_800EDBFC + 1) * 3 + D_800EE5B8[D_800EDBFC].unk0];
        }
        D_800EDB1C = 3;
        D_800EDB18 = 0x80;
        D_800EDB5C = 0;
        func_800C1184(5);
    }
    if (D_800EC0FC[D_800EDBFC] == 0x2F && !(D_800EDC00 & D_800C7968[D_800EDBFC ^ 1])) {
        D_800EDB1C = 3;
        D_800EDB18 = 0x80;
        D_800EDB5C = 0;
        func_800C1184(3);
        func_800C1184(4);
        func_800C1184(2);
        if (D_800EDB68[D_800EDBFC ^ 1][D_800EDB78] == 5) {
            D_800EDBA8[D_800EDBFC ^ 1].unk0 = 2;
            if (D_800EE5B8[D_800EDBFC ^ 1].unk2C > 0) {
                D_800EE5B8[D_800EDBFC ^ 1].unk2C--;
                D_800EDC00 |= 0x40000;
            }
            D_800EF890[D_800EDBFC] = (&D_800C91E8[D_800EDBFC])[15];
        } else {
            D_800EF890[D_800EDBFC] = D_800C91E8[D_800EE5B8[D_800EDBFC].unk0 + (D_800EDBFC + 3) * 3];
        }
    }
    if (D_800EC0FC[D_800EDBFC] == 0x39) {
        if (D_800EDB68[D_800EDBFC ^ 1][D_800EDB78] != 5) {
            D_800EDB1C = 1;
            D_800EDB18 = 0x18;
            D_800EDB5C = 0xFF;
        }
    }
    if (D_800EC0FC[D_800EDBFC] == 0x3F) {
        func_800C1184(5);
        if (D_800EDC00 & 0x40000) {
            D_800EDC00 &= ~0x40000;
            D_800EF890[D_800EDBFC] = D_800C91E8[(D_800EDBFC + 1) * 3 + D_800EE5B8[D_800EDBFC].unk0];
        }
    }
    if (D_800EC0FC[D_800EDBFC] == 0x49) {
        if (D_800EDB68[D_800EDBFC ^ 1][D_800EDB78] == 5 && D_800EDB68[D_800EDBFC][D_800EDB78] == 4) {
            D_800EDB1C = 3;
            D_800EDB18 = 0x80;
            D_800EDB5C = 0;
            D_800EF890[D_800EDBFC] = D_800C91E8[D_800EE5B8[D_800EDBFC].unk0 + (D_800EDBFC + 3) * 3];
        }
    }
    if (D_800EC0FC[D_800EDBFC] == 0x51) {
        if (D_800EDB68[D_800EDBFC ^ 1][D_800EDB78] == 5) {
            D_800EDB1C = 1;
            D_800EDB18 = 0x18;
            D_800EDB5C = 0xFF;
        }
    }
    if (D_800EC0C8[D_800EE5B8[D_800EDBFC].unk0][D_800EDBFC] == 0) {
        func_800C1184(5);
        D_800EDB7C[D_800EDBFC] = -1;
        if (D_800EDB7C[D_800EDBFC ^ 1] != 1 && !(D_800EDC00 & 0x2000000)) {
            D_800EDB1C = 1;
            D_800EDB18 = 0x18;
            D_800EDB5C = 0xFF;
        }
    }
}

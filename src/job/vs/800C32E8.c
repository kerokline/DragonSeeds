#include "common.h"

/* JP (JP disc) has another layout of D_80084350: 0xD80 bytes for each
   element, and entries of 0x72 bytes from offset 0x36E (the entry count
   is a guess). The member keeps its US name. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x70];
} Struct_80084350_e;

typedef struct {
    u8 pad0[0x36E];
    Struct_80084350_e unk38E[22];
    u8 padD3A[0x46];
} Struct_80084350;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x80];
} Struct_80084350_e;

typedef struct {
    u8 pad0[0x38E];
    Struct_80084350_e unk38E[24];
    u8 padFBE[0x42];
} Struct_80084350;
#endif

typedef struct {
    s16 unk0[3][2];
    s16 unkC[2];
} Struct_800EC0C8;

typedef struct {
    s16 unk0[4];
    s16 unk8[2];
} Struct_80084340;

extern s32 D_800EDBFC;
extern s16 D_800EDB7C[];
extern s16 D_800EC0FC[];
extern Struct_800EC0C8 D_800EC0C8;
extern s32 D_8008D610[];
extern s16 D_800EB870[];
extern s32 D_800EDC00;
extern s32 D_800C8D54[];
extern s32 D_800EF890[];
extern s32 D_800C91B0[][2];
extern Struct_80084340 D_80084340;
extern Struct_80084350 D_80084350[];
extern s32 D_800C7968[];
extern s32 D_800EDB1C;
extern s32 D_800EDB18;
extern s32 D_800EDB5C;

/* US 0x800C32E8 */
void func_800C32E8(void) {
    s32 i;
    u32 lv;

    if (D_800EDB7C[D_800EDBFC] & 0x8000) {
        D_800EDB7C[D_800EDBFC] &= 0x7FFF;
        D_800EC0FC[D_800EDBFC] = 0;
        D_800EC0C8.unkC[D_800EDBFC] = 2;
        if (D_8008D610[2] == 0) {
            D_800EC0C8.unkC[D_800EDBFC] = 1;
        }
        D_800EB870[D_800EDBFC] = 0;
        if (D_800EDC00 & D_800C8D54[D_800EDBFC]) {
            D_800EF890[D_800EDBFC] = D_800C91B0[3][D_800EDBFC];
            D_800EC0C8.unkC[D_800EDBFC] = 3;
        } else {
            lv = D_80084350[D_800EDBFC].unk38E[D_80084340.unk8[D_800EDBFC]].unk1 >> 1;
            if (lv < 13) {
                D_800EF890[D_800EDBFC] = D_800C91B0[0][D_800EDBFC];
            } else if (lv < 26) {
                D_800EF890[D_800EDBFC] = D_800C91B0[1][D_800EDBFC];
            } else {
                D_800EF890[D_800EDBFC] = D_800C91B0[2][D_800EDBFC];
            }
        }
    }
    if (D_8008D610[2] == 0 && D_800EC0FC[D_800EDBFC] == 10 &&
        !(D_800EDC00 & D_800C7968[D_800EDBFC ^ 1])) {
        D_800EDB1C = 2;
        D_800EDB18 = 0x80;
        D_800EDB5C = 0;
        for (i = 0; i < 3; i++) {
            D_800EC0C8.unk0[i][0] = 0;
            D_800EC0C8.unk0[i][1] = 0;
        }
        lv = D_80084350[D_800EDBFC].unk38E[D_80084340.unk8[D_800EDBFC]].unk1 >> 1;
        if (lv < 13) {
            D_800EF890[D_800EDBFC] = D_800C91B0[4][D_800EDBFC];
        } else if (lv < 26) {
            D_800EF890[D_800EDBFC] = D_800C91B0[5][D_800EDBFC];
        } else {
            D_800EF890[D_800EDBFC] = D_800C91B0[6][D_800EDBFC];
        }
    }
    if (D_800EC0C8.unkC[D_800EDBFC] == 0) {
        D_800EDB7C[D_800EDBFC] = -1;
    }
}

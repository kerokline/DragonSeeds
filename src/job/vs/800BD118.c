#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_80092028;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    s16 unk0[4][2];
} Struct_800EC0C8;

extern s32 D_800F0518;
extern s32 D_800EDC00;
extern s32 D_800EDBA0;
extern Struct_80092028 D_80092028;
extern s32 D_800884A4;
extern s32 D_800EDB58;
extern s32 D_8008D610[];
extern s16 D_80084342[];
extern s32 D_8008D664;
extern void (*D_800C8E4C[])(void);
extern void (*D_800EE0D0)(void);
extern Struct_800EDBB8 D_800EDBB8[];
extern Struct_800EE5B8 D_800EE5B8[];
extern u8 D_800C8E74[][16];
extern s32 D_800EF890[];
extern s32 D_800C8E64[];
extern s16 D_800EDB7C[];
extern Struct_800EC0C8 D_800EC0C8;
extern s32 D_800EDB1C;
extern s32 D_800EDB18;
extern s32 D_800EDB5C;

/* US 0x800BD118 */
void func_800BD118(void) {
    s32 i;
    s32 j;

    if (D_800F0518 < 0) {
        if (D_800EDC00 & 0x1000000) {
            D_800EDBA0 = 0x708;
        }
        D_80092028.unk2 = 0x800;
        D_80092028.unkA = 0;
        D_800F0518 &= 0x7FFFFFFF;
        D_8008D610[21] = 0x80000001;
        D_800884A4 = -1;
        D_800EDC00 &= ~0x600;
        D_800EDB58 = 0;
        if (D_80084342[0] == 2) {
            if (D_800EDC00 & 0x8000) {
                D_8008D610[21] = 0x80000002;
            } else {
                D_8008D610[21] = 0x80000003;
            }
        }
    }
    D_800EE0D0 = D_800C8E4C[D_8008D664];
    D_800EE0D0();
    for (i = 0; i < 2; i++) {
        if (D_800EDBB8[i].unk0 == 8 &&
            D_800EDBB8[i].unk4 == D_800C8E74[D_800EE5B8[i].unk38][D_800EE5B8[i].unk3C]) {
            D_800EF890[i] = D_800C8E64[i];
            D_800EDB7C[i] = 0x8002;
            for (j = 0; j < 4; j++) {
                D_800EC0C8.unk0[j][i] = 0;
            }
            if (!(D_800EDC00 & 0x2000000)) {
                D_800EDC00 |= 0x2000000;
                D_800EDB1C = 1;
                D_800EDB18 = 0x18;
                D_800EDB5C = 0xFF;
            }
        }
    }
}

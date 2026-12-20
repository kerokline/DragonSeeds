#include "common.h"

typedef struct {
    u8 unk0[8];
} Struct_80092028;

typedef struct {
    u8 unk0[0x50];
} Struct_80091DF8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u16 unk0;
    u8 pad2[0x3A];
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
} Struct_8008D610;

void func_8001B25C(Struct_80092028 *arg0, Struct_80091DF8 *arg1);
void Model_PoseAndDraw(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8009E698(s32 arg0);
void func_8009FCE0(s16 arg0);

extern s16 D_800C474C[];
extern Struct_8008D610 D_8008D610;
extern s32 D_800C790C[];
extern Struct_80092028 D_80092028[];
extern Struct_80091DF8 D_80091DF8[];
extern Struct_800EDBB8 D_800EDBB8[];
extern s32 D_800C7960[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDC00;
extern Struct_80092028 D_80092038[];
extern Struct_80091DF8 D_80091E98[];
extern s32 D_800EF0E8;
extern s32 D_8008D658;

/* US 0x800BFFF4 */
void func_800BFFF4(void) {
    s32 i;

    D_800C474C[0] = 0;
    D_800C474C[1] = 0;
    for (i = 0; i < 2; i++) {
        func_8001B25C(&D_80092028[i], &D_80091DF8[i]);
        if (D_8008D610.unk48 != D_800C790C[i] && D_8008D610.unk48 != D_800C790C[i + 2] &&
            (s16)D_8008D610.unk48 != D_800C790C[i + 4] && (s16)D_8008D610.unk48 != D_800C790C[i + 6] &&
            (s16)D_8008D610.unk48 != D_800C790C[i + 8] && (s16)D_8008D610.unk48 != D_800C790C[i + 10]) {
            Model_PoseAndDraw(D_800EDBB8[i].unk0, D_800EDBB8[i].unk4, D_800C7960[i], 0x801A2000, i);
            if (D_800EE5B8[i].unk3C == 10 && D_800EDBB8[i].unk0 >= 0 &&
                (D_800EDBB8[i].unk0 < 3 || D_800EDBB8[i].unk0 == 6)) {
                D_800C474C[i] = D_800EE5B8[i].unk0 + 1;
            }
        }
    }
    func_8009E698((D_800EDC00 >> 9) & 3);
    for (i = 0; i < 2; i++) {
        if (D_8008D610.unk48 != D_800C790C[i]) {
            func_8009FCE0(i);
        }
    }
    func_8001B25C(&D_80092038[0], &D_80091E98[0]);
    func_8001B25C(&D_80092038[1], &D_80091E98[1]);
    D_8008D658 = D_800EF0E8;
}

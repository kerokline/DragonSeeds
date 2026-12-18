#include "common.h"

typedef struct {
    u32 unk0;
    u8 pad4[0xC];
} Struct_800931F8;

typedef struct {
    u8 unk0[20];
} Struct_8005AC58;

void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
void func_80035360(Struct_800931F8 *arg0, Struct_8005AC58 *arg1, u16 arg2);

extern s16 D_800972FC;
extern s32 D_800EDB5C;
extern s32 D_800EDB1C;
extern s32 D_800EDB18;
extern u32 D_800EDC00;
extern Struct_800931F8 D_800931F8[];
extern Struct_8005AC58 D_8005AC58[];
extern u16 D_8008A848;

/* US 0x800C3E58 */
void func_800C3E58(void) {
    func_8001AF50(D_800972FC, 0, -0xA0, -0x78, 0x140, 0xF0, D_800EDB5C, D_800EDB5C, D_800EDB5C);
    switch (D_800EDB1C) {
    case 0:
        D_800EDB5C += D_800EDB18;
        if (D_800EDB5C >= 0xFF) {
            D_800EDB18 = 0;
            D_800EDB5C = 0xFF;
            D_800EDB1C = -1;
            D_800EDC00 &= ~0x2000000;
        }
        D_800931F8[D_800972FC].unk0 = 0x60000000;
        func_80035360(&D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], D_8008A848 - 2);
        break;
    case 1:
        D_800EDC00 |= 0x2000000;
        D_800EDB5C -= D_800EDB18;
        if (D_800EDB5C <= 0) {
            D_800EDB5C = 0;
            D_800EDB18 = 0;
            D_800EDB1C = -1;
        }
        D_800931F8[D_800972FC].unk0 = 0x60000000;
        func_80035360(&D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], D_8008A848 - 2);
        break;
    case 2:
    case 3:
        D_800EDB5C += D_800EDB18;
        if (D_800EDB5C >= 0xFF) {
            D_800EDB5C = 0xFF;
            D_800EDB18 = -D_800EDB18;
            if (D_800EDB1C == 2) {
                D_800EDC00 |= 0x2000000;
            }
        }
        if (D_800EDB5C <= 0) {
            D_800EDB5C = 0;
            D_800EDB18 = 0;
            D_800EDB1C = -1;
        }
        func_80035360(&D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], 0);
        D_800931F8[D_800972FC].unk0 = 0x50000000;
        break;
    }
}

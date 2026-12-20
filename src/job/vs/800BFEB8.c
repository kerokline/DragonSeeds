#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_80092170;

typedef struct {
    u8 unk0[20];
} Struct_8005AC58;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_800EDBA8;

void func_8001E1E8(s32 arg0, Struct_80092170 *arg1, s32 arg2, s32 arg3);
void func_80035E30(Struct_80092170 *arg0, Struct_8005AC58 *arg1, s32 arg2);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A938(void);

extern Struct_80092170 D_80092170;
extern s16 D_800972FC;
extern Struct_8005AC58 D_8005AC58[];
extern s32 gPadPressed;
extern s32 D_800EDBA0;
extern s32 D_800EDB1C;
extern s16 D_80084344;
extern s32 D_800884A4;
extern Struct_800EDBA8 D_800EDBA8;

/* US 0x800BFEB8 */
void func_800BFEB8(void) {
    s32 t;

#ifdef VERSION_JP
    func_8001E1E8(9, &D_80092170, 0, 0);
#else
    func_8001E1E8(7, &D_80092170, 0, 0);
#endif
    D_80092170.unk4 = -0x8C;
    D_80092170.unk6 = 0x54;
    D_80092170.unk8 = 0x70;
    D_80092170.unkA = 0x10;
    func_80035E30(&D_80092170, &D_8005AC58[D_800972FC], 1);
#ifdef VERSION_JP
    if (gPadPressed & 0x08000800) {
#else
    if (gPadPressed != 0) {
#endif
        D_800EDBA0 = 0x708;
    }
    if (D_800EDBA0 == 0x708) {
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800EDB1C = -1;
    }
#ifdef VERSION_JP
    if (D_800EDBA0 >= 0x713) {
#else
    t = D_800EDBA0;
    if (t >= 0x708) {
        D_800EDB1C = -1;
    }
    if (t >= 0x713) {
#endif
        D_80084344 = -1;
        D_800884A4 = -1;
        func_8001A938();
        D_800EDBA8.unk0 = -1;
        D_800EDBA8.unk8 = -1;
    }
    D_800EDBA0++;
}

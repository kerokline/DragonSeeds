#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800187F4(s32 arg0);
void func_800168F4(char *name, s32 dst);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_800197AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);
void func_8001A7B8(s16 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void func_800BF980(void);
void func_800BFAE4(s32 arg0);
void func_800BFC08(s32 arg0);
void func_800BC434(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* The field name is the US offset. JP has shorter name fields before it. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xB1A];
#else
    /* 0x000 */ u8 unk0[0xC4A];
#endif
    /* 0xC4A */ u16 unkC4A;
} Unk84350;

extern s16 D_8008A77A;
extern char D_8009DE74[];
extern s32 D_8010D230[];
extern s32 D_8010D234;
extern s32 D_800E48D4;
extern s32 D_800E48F4;
extern u8 D_8009386C;
extern s32 D_8010D1F8[];
extern s32 D_8010D1FC;
extern Unk84350 D_80084350;
extern s16 D_8008A756;
extern u16 D_80084F9A;
extern s32 D_800F37B4[];
extern s32 D_8010D140;
extern s32 gPadPressed;
extern u8 D_80092078[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern s32 D_80084584;
extern s32 D_8008A778;
extern Unk24 D_80092290[];
extern u8 D_8008A7D8[][20];

/* US 0x800B88F8. The first argument of func_800BC434 goes through a local:
   then the -1 stack argument is stored from $a3, as in retail. */
void ForestFarewell_Run(void) {
    s32 i;
    s32 arg;

    if (D_8008A77A != 0) {
        func_800187F4(6);
        func_800168F4(D_8009DE74, 0x80160000);
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        func_8001AF50(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        func_800197AC(0, 0xAC, 0x140, 0x44);
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(6, 1, 0x240, 0x31C, 0x1000000, 0x90, 0x1F0, 0x80, 0x20, 0, 0x1E0, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001ACC4(D_800E48D4);
        func_80019130(D_800E48F4);
        func_8001A7B8(0);
        D_8009386C = 0;
        D_8010D1FC = 0;
        D_8008A77A = 0;
        D_80084350.unkC4A |= 1;
    }
    switch (D_8010D1F8[1]) {
    case 0:
        func_80014A68(0x10000, 0x20, 0x50000000, 0);
        D_8010D1F8[1]++;
    case 1:
        if (D_8008A756 == 0) {
            D_8010D1F8[1]++;
        }
        break;
    case 2:
        func_800BF980();
        if (!(D_80084F9A & 0x10)) {
            D_8010D234 = 0;
        } else {
            D_8010D234 = 1;
        }
        D_80084350.unkC4A |= 0x10;
        D_8010D1F8[1]++;
    case 3:
        arg = D_800F37B4[D_8010D234];
        func_800BC434(arg, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (D_8010D140 != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            D_8010D1F8[1]++;
        }
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 4:
        func_80014A68(0x10001, 0x20, 0x50000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        D_8010D1F8[1]++;
    case 5:
        if (D_8008A756 == 0) {
            D_8010D1F8[1]++;
        }
        arg = D_800F37B4[D_8010D234];
        func_800BC434(arg, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        break;
    default:
        if (D_80084584 == 6) {
            D_8010D1F8[0] = 0;
        } else {
            D_8010D1F8[0] = 4;
        }
        D_8008A778 = 0x10001;
        break;
    }
    func_800BFC08(0);
    func_800193DC(D_8010D230[0] - 8, -0x68, D_8010D230[2], 0x40);
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], D_8008A7D8[D_800972FC], 1);
    }
}

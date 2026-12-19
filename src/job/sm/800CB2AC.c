#include "sm.h"

/* A PsyQ POLY_G4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 r1;
    /* 0x0D */ u8 g1;
    /* 0x0E */ u8 b1;
    /* 0x0F */ u8 pad1;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 r2;
    /* 0x15 */ u8 g2;
    /* 0x16 */ u8 b2;
    /* 0x17 */ u8 pad2;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 r3;
    /* 0x1D */ u8 g3;
    /* 0x1E */ u8 b3;
    /* 0x1F */ u8 pad3;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
} POLY_G4;

/* Functions in the US exe that are not named yet. */
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035E30(void *arg0, void *arg1, s32 arg2);
void func_800468F0(s32 arg0);
void func_80046C6C(s32 arg0);
void func_800499C0(void *arg0, s32 arg1);
void func_800499F0(void *arg0, s32 arg1);
void func_80049A40(void *arg0);

void func_800BC434(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800BF980(void);
void func_800D6870(Unk24 arg0, Unk24 arg1);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8005ACA8;
extern u8 D_80100BD0;
extern u8 D_8010DAA0;
extern u8 D_8010D388;
extern u8 D_8010D389;
extern s16 D_8008A750[];
extern u8 D_80100CDD;
extern Unk24 D_80092170[];
extern void *D_8010DAF0;
extern u8 D_80101450[];
extern u8 D_80107DA4[];
extern u8 D_80109DA0[];
extern u8 D_801023FC[];
extern u8 D_80101FD0[];
extern u8 D_801061D4[];
extern u8 D_801045D4[];
extern u8 D_801048A8[];
extern u8 D_801051E8[];
extern u8 D_801052F4[];
extern u8 D_80105B94[];
extern u8 D_801014F0[];
extern u8 D_801015FC[];
extern u8 D_801017A0[];
extern u8 D_8010538C[];
extern u8 D_801020DC[];
extern u8 D_801067A8[];
#ifdef VERSION_JP
/* JP text objects (JP addresses) that have no US name yet. */
extern u8 D_800F8468_jp[];
extern u8 D_800F4EA0_jp[];
extern u8 D_800F769C_jp[];
extern u8 D_800F672C_jp[];
extern u8 D_800F68CC_jp[];
extern u8 D_800F6D44_jp[];
extern u8 D_800F6DAC_jp[];
extern u8 D_800F6E14_jp[];
extern u8 D_800F72F4_jp[];
extern u8 D_80101B80[];
extern u8 D_80101708[];
extern u8 D_800F783C_jp[];
extern u8 D_800F7A38_jp[];
#endif
extern s32 D_8010DAA4;
extern s32 D_8010DAB4;
extern POLY_G4 D_8010DAB8;
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern void (*D_80100C74[])(void);

/* US 0x800CB2AC */
void func_800CB2AC(void) {
    s16 i;

#ifndef VERSION_JP
    if (D_8005ACA8 == 0) {
        D_8010D388 = D_80100BD0;
        D_8010D389 = D_8010DAA0;
    } else {
        D_80100BD0 = D_8010D388;
        D_8010DAA0 = D_8010D389;
    }
#endif
    if (D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if (D_80100CDD == 1 && D_80092170[7].unk4 == 0 &&
                D_80092170[6].unk14 == 0x80) {
#ifdef VERSION_JP
                if (D_8010DAF0 == D_800F8468_jp || D_8010DAF0 == D_80109DA0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0, -1);
                } else if (D_8010DAF0 == D_800F4EA0_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0xD, -1);
                } else if (D_8010DAF0 == D_801014F0 || D_8010DAF0 == D_801015FC ||
                           D_8010DAF0 == D_801023FC || D_8010DAF0 == D_800F769C_jp ||
                           D_8010DAF0 == D_800F672C_jp || D_8010DAF0 == D_800F68CC_jp ||
                           D_8010DAF0 == D_800F6D44_jp || D_8010DAF0 == D_800F6DAC_jp ||
                           D_8010DAF0 == D_800F6E14_jp || D_8010DAF0 == D_800F72F4_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110000);
                } else if (D_8010DAF0 == D_80101B80) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 2);
                } else if (D_8010DAF0 == D_80101FD0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110003);
                } else if (D_8010DAF0 == D_80101708) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0xD);
                } else if (D_8010DAF0 == D_801017A0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110013);
                } else if (D_8010DAF0 == D_800F783C_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x11000D);
                } else if (D_8010DAF0 == D_801020DC) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x11002B);
                } else if (D_8010DAF0 == D_800F7A38_jp) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0, 0x11005E);
                } else {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
                }
#else
                if (D_8010DAF0 == D_80101450 || D_8010DAF0 == D_80107DA4 ||
                    D_8010DAF0 == D_80109DA0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0x13, -1);
                } else if (D_8010DAF0 == D_801023FC) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110007);
                } else if (D_8010DAF0 == D_80101FD0 || D_8010DAF0 == D_801061D4 ||
                           D_8010DAF0 == D_801045D4 || D_8010DAF0 == D_801048A8 ||
                           D_8010DAF0 == D_801051E8 || D_8010DAF0 == D_801052F4 ||
                           D_8010DAF0 == D_80105B94) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110000);
                } else if (D_8010DAF0 == D_801014F0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110013);
                } else if (D_8010DAF0 == D_801015FC || D_8010DAF0 == D_801017A0) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110026);
                } else if (D_8010DAF0 == D_8010538C) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x110039);
                } else if (D_8010DAF0 == D_801020DC) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, 0x11005F);
                } else if (D_8010DAF0 == D_801067A8) {
                    func_800BC434(D_8010DAF0, 8, 0xB0, 0x13, 0x1100AB);
                } else {
                    func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
                }
#endif
            } else if (D_80100CDD == 0) {
                D_80100CDD = 1;
                func_800BF980();
            }
        }
        if (D_8008A750[3] == 0 && D_8008A750[0] != 0) {
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, 0);
        }
    }
    if (D_80092170[7].unk4 == 0 && D_80092170[6].unk14 == 0x80 && D_80100CDD != 2 &&
        (D_8010DAA4 != 4 || D_8010DAB4 != 3)) {
        func_800D6870(D_80092170[8], D_80092170[9]);
    }
    if (D_80092170[7].unk4 != 0xC4 && D_80092170[6].unk14 == 0x80 && D_80100CDD != 2 &&
        (D_8010DAA4 != 4 || D_8010DAB4 != 3)) {
        func_80035E30(&D_80092170[7], D_8008A7D8[D_800972FC], 0);
    }
    if (D_80092170[7].unk4 == 0 && D_80092170[6].unk14 == 0x80 && D_80100CDD != 2 &&
        D_8010DAB4 != 3) {
        func_80049A40(&D_8010DAB8);
        func_800499C0(&D_8010DAB8, 1);
        func_800499F0(&D_8010DAB8, 1);
        D_8010DAB8.x0 = -0xA0;
        D_8010DAB8.y0 = 0x34;
        D_8010DAB8.x1 = 0xA0;
        D_8010DAB8.y1 = 0x34;
        D_8010DAB8.x2 = -0xA0;
        D_8010DAB8.y2 = 0x78;
        D_8010DAB8.x3 = 0xA0;
        D_8010DAB8.y3 = 0x78;
        D_8010DAB8.r0 = 0;
        D_8010DAB8.g0 = 0x32;
        D_8010DAB8.b0 = 0x96;
        D_8010DAB8.r1 = 0;
        D_8010DAB8.g1 = 0x32;
        D_8010DAB8.b1 = 0x96;
        D_8010DAB8.r2 = 0;
        D_8010DAB8.g2 = 0;
        D_8010DAB8.b2 = 0;
        D_8010DAB8.r3 = 0;
        D_8010DAB8.g3 = 0;
        D_8010DAB8.b3 = 0;
        func_80035440(&D_8010DAB8, D_8008A7D8[D_800972FC], 0);
    }
    D_80100C74[D_8010DAA4]();
    for (i = 0; i < 2; i++) {
        D_80092170[6].unkC = i * 2 + 7;
        D_80092170[6].unk8 = 0x100 - i * 192;
        D_80092170[6].unkA = 0xF0;
        D_80092170[6].unk4 = i * 256 - 0xA0;
        D_80092170[6].unk6 = -0x78;
        func_80035E30(&D_80092170[6], D_8008A7D8[D_800972FC], 1);
    }
    func_80046C6C(0);
    func_800468F0(1);
}

#include "common.h"

#ifdef VERSION_JP
/* JP: a shorter name (two-byte characters) and three values, not one. */
typedef struct {
    s16 unk0[12];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 pad28[0x58];
} S22F0;
#else
typedef struct {
    s16 unk0[20];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x4C];
} S22F0;
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S8AF0;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    u8 unkE;
    u8 unkF;
} S2170;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} S8154;

typedef struct {
    u8 data[0x14];
} S5AC58;

extern S22F0 D_800922F0[][15];
extern S8AF0 D_800A8AF0[];
extern s16 D_800A807C[];
extern S2170 D_80092170;
extern S8154 D_800A8154[];
extern S5AC58 D_8005AC58[];
extern s16 D_800972FC;
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16, s16, s32, s32);
void func_800A4E98(s32, s32, s32, s32);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001B324(s32 *, s32 *);
void func_80035610(S2170 *, S5AC58 *, s32);

/* US 0x800A55A0 (JOB/TM.X). The same code as JOB/VM.X 0x800A7CC8. */
#ifdef VERSION_JP
/* JP 0x800A3854: the same panel with the JP text layout. */
void func_800A55A0(s32 arg0) {
    s32 buf[8];
    s32 n;

    for (n = 0; n < 3; n++) {
        Text_DrawGlyph(D_800A807C[n], n * 32 + 0x38 + arg0 * 160, 0x78, 3);
    }
    func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk18;
    func_8001B324(&n, buf);
    for (n = 0; n < 4; n++) {
        D_80092170.unk6 = 0;
        D_80092170.unk4 = n * 8 - 0x88 + arg0 * 160;
        D_80092170.unkE = D_800A8154[buf[n + 4]].unk0;
        D_80092170.unkF = D_800A8154[buf[n + 4]].unk2;
        func_80035610(&D_80092170, &D_8005AC58[D_800972FC], 3);
    }
    func_800A4E98(n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk1C, arg0 * 160 + 0x48, 0x78, 2);
    func_800A4E98(n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk20, arg0 * 160 + 0x68, 0x78, 2);
    for (n = 0; n < 6; n++) {
        Text_DrawGlyph(D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk0[n], n * 16 + 0x20 + arg0 * 160, 0x68, 3);
    }
}
#else
void func_800A55A0(s32 arg0) {
    s32 buf[8];
    s32 n;
    s32 i;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk2C - 1;
    for (i = 0; i < 9; i++) {
        Text_DrawGlyph(D_800A807C[n * 9 + i], i * 8 + 0x10 + arg0 * 160, 0x79, 3);
    }
    func_800A4E98(n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk30, arg0 * 160 + 0x58, 0x78, 2);
    Text_DrawGlyph(0x5AF, arg0 * 160 + 0x68, 0x77, 3);
    func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk28;
    func_8001B324(&n, buf);
    for (n = 0; n < 4; n++) {
        D_80092170.unk6 = 0;
        D_80092170.unk4 = n * 8 - 0x30 + arg0 * 160;
        D_80092170.unkE = D_800A8154[buf[n + 4]].unk0;
        D_80092170.unkF = D_800A8154[buf[n + 4]].unk2;
        func_80035610(&D_80092170, &D_8005AC58[D_800972FC], 3);
    }
    for (n = 0; n < 10; n++) {
        Text_DrawGlyph(D_800922F0[arg0][D_800A8AF0[arg0].unk0 + D_800A8AF0[arg0].unk4].unk0[n], n * 8 + 0x28 + arg0 * 160, 0x68, 3);
    }
}
#endif

#include "common.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    s32 unk3C;
} Struct_800EE5B8;

void func_8009FAC0(void);
/* func_800AFE8C, func_800B05DC, func_800AE240, func_800AE380 and func_800AE5E4
   take one argument in src/job/vs, but retail passes arg0 in a1 to each: the
   caller saw a two-argument prototype. */
void func_800AE018(s32 arg0, u8 *arg1);
void func_800AFE8C(s32 arg0, u8 *arg1);
void func_800AC8FC(s16 arg0, u8 *arg1);
void func_800AC03C(s16 arg0, u8 *arg1);
void func_800AC2C0(s16 arg0, u8 *arg1);
void func_800AD738(s16 arg0, u8 *arg1);
void func_800AD874(s16 arg0, u8 *arg1);
void func_800AC724(s32 arg0, u8 *arg1);
void func_800AD01C(s16 arg0, u8 *arg1);
void func_800AD190(s16 arg0, u8 *arg1);
void func_800AD2E8(s16 arg0, u8 *arg1);
void func_800ADD90(s16 arg0, u8 *arg1);
void func_800ADBC4(s16 arg0, u8 *arg1, s16 arg2);
void func_800ADA1C(s16 arg0, u8 *arg1);
void func_800AD4AC(s16 arg0, u8 *arg1);
void func_800ADED4(s16 arg0, u8 *arg1);
void func_800AC548(s16 arg0, u8 *arg1);
void func_800ACB0C(s16 arg0, u8 *arg1);
void func_800ACD94(s16 arg0, u8 *arg1);
void func_800AEB04(s32 arg0, u8 *arg1);
void func_800AEE30(s32 arg0, u8 *arg1);
void func_800AF0EC(s32 arg0, u8 *arg1);
void func_800B05DC(s32 arg0, u8 *arg1);
void func_800AE240(s32 arg0, u8 *arg1);
void func_800AF640(s32 arg0, u8 *arg1);
void func_800AE380(s32 arg0, u8 *arg1);
void func_800AF8DC(s32 arg0, u8 *arg1);
void func_800AE5E4(s32 arg0, u8 *arg1);
void func_800AFB78(s32 arg0, u8 *arg1);

/* Fill both buffers of a pair of POLY_FT4 tables: tbl[idx * 2] and
   tbl[idx * 2 + 1]. The s32 copy n and the counters m and q are their own
   pseudos in each use (see NOTES.md): this sets the register choice. */
#define POLY_FILL(tbl, idx, cnt, c, t)               \
    {                                                \
        s32 n = (idx);                               \
        s32 m;                                       \
        s32 q;                                       \
        POLY_FT4 *p;                                 \
        for (m = 0; m < 2; m++) {                    \
            for (q = 0; q < (cnt); q++) {            \
                p = &(tbl)[n * 2 + m][q];            \
                p->tag = 0x09000000;                 \
                p->clut = (c);                       \
                p->code = 0x2E;                      \
                p->tpage = (t);                      \
            }                                        \
        }                                            \
    }

extern Struct_800EE5B8 D_800EE5B8[];
extern s16 D_800ECF30[];
extern s16 D_800EC0F8[];
extern u8 *D_800C9334;
extern u8 D_800CB870[];
extern POLY_FT4 *D_800C97F0[];
extern POLY_FT4 *D_800EC808[][8];
extern POLY_FT4 *D_800ECB90[][4];
extern u8 *D_800EC0E8[];
extern u8 *D_800ECA00[];
extern u8 *D_800ED7A0[];
extern POLY_FT4 *D_800ED720[][2];
extern u8 *D_800EC7F8[];
extern u8 *D_800ECA18[];
extern u8 *D_800ECA28[];
extern u8 *D_800ED740[];
extern u8 *D_800ED588[];
extern POLY_FT4 *D_800ED778[][2];
extern POLY_FT4 *D_800ED750[][2];
extern POLY_FT4 *D_800ECF98[][5];
extern u8 *D_800ED690[];
extern u8 *D_800ED010[];
extern u8 *D_800ED638[];
extern u8 *D_800ECFF8[];
extern POLY_FT4 *D_800CB810[];

/* US 0x800B82C0 */
void func_800B82C0(u8 *arg0) {
    s16 i;
    s16 j;
    s16 k;

    func_8009FAC0();
    for (i = 0; i < 2; i++) {
        if (D_800EE5B8[i].unk3C < 3) {
            D_800ECF30[i] = 0;
        } else if (D_800EE5B8[i].unk3C < 5) {
            D_800ECF30[i] = 1;
        } else if (D_800EE5B8[i].unk3C == 9) {
            D_800ECF30[i] = 4;
        } else if (D_800EE5B8[i].unk3C < 10) {
            D_800ECF30[i] = 2;
        } else {
            D_800ECF30[i] = 3;
        }
        D_800EC0F8[i] = D_800EE5B8[i].unk0;
    }
    D_800C9334 = D_800CB870;
    for (i = 0; i < 2; i++) {
        if (D_800EC0F8[i] == 0) {
            D_800C97F0[i * 2] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x4B0;
            D_800C97F0[i * 2 + 1] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x4B0;
            POLY_FILL(D_800C97F0, i, 0x1E, 0x3C1C, 0x27);
        } else if (D_800EC0F8[i] == 1) {
            D_800C97F0[i * 2] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x320;
            D_800C97F0[i * 2 + 1] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x320;
            POLY_FILL(D_800C97F0, i, 0x14, 0x3CDC, 0x29);
        } else {
            D_800C97F0[i * 2] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x140;
            D_800C97F0[i * 2 + 1] = (POLY_FT4 *)D_800C9334;
            D_800C9334 += 0x140;
            POLY_FILL(D_800C97F0, i, 8, 0x3CDE, 0x29);
        }
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 8; k++) {
                D_800EC808[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                D_800C9334 += 0xF0;
            }
        }
        func_800AE018(i, arg0);
        func_800AFE8C(i, arg0);
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                D_800ECB90[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                D_800C9334 += 0x280;
            }
        }
        func_800AC8FC(i, arg0);

        D_800EC0E8[i * 2] = D_800C9334;
        D_800C9334 += 0x500;
        D_800EC0E8[i * 2 + 1] = D_800C9334;
        D_800C9334 += 0x500;
        func_800AC03C(i, arg0);

        D_800ECA00[i * 2] = D_800C9334;
        D_800C9334 += 0x500;
        D_800ECA00[i * 2 + 1] = D_800C9334;
        D_800C9334 += 0x500;
        func_800AC2C0(i, arg0);

        D_800ED7A0[i * 2] = D_800C9334;
        D_800C9334 += 0x28;
        D_800ED7A0[i * 2 + 1] = D_800C9334;
        D_800C9334 += 0x28;
        func_800AD738(i, arg0);

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                D_800ED720[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                D_800C9334 += 0x7D0;
            }
        }
        func_800AD874(i, arg0);

        D_800EC7F8[i * 2] = D_800C9334;
        D_800C9334 += 0x7D0;
        D_800EC7F8[i * 2 + 1] = D_800C9334;
        D_800C9334 += 0x7D0;
        func_800AC724(i, arg0);

        if (D_800ECF30[i] < 2) {
            D_800ECA18[i * 2] = D_800C9334;
            D_800C9334 += 0x280;
            D_800ECA18[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x280;
            func_800AD01C(i, arg0);

            D_800ECA28[i * 2] = D_800C9334;
            D_800C9334 += 0x280;
            D_800ECA28[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x280;
            func_800AD190(i, arg0);

            D_800ED740[i * 2] = D_800C9334;
            D_800C9334 += 0x1A0;
            D_800ED740[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x1A0;
            func_800AD2E8(i, arg0);

            if (D_800ECF30[i] == 0) {
                D_800ED588[i * 2] = D_800C9334;
                D_800C9334 += 0xC8;
                D_800ED588[i * 2 + 1] = D_800C9334;
                D_800C9334 += 0xC8;
                func_800ADD90(i, arg0);

                if (D_800EC0F8[i] == 1) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            D_800ED778[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x7D0;
                        }
                    }
                    func_800ADA1C(i, arg0);
                } else if (D_800EC0F8[i] == 2) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            D_800ED750[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x7D0;
                        }
                    }
                    func_800ADBC4(i, arg0, 0x32);
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 5; k++) {
                            D_800ECF98[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x258;
                        }
                    }
                    func_800AD4AC(i, arg0);
                }
            } else {
                D_800ED690[i * 2] = D_800C9334;
                D_800C9334 += 0xC8;
                D_800ED690[i * 2 + 1] = D_800C9334;
                D_800C9334 += 0xC8;
                func_800ADED4(i, arg0);

                D_800ED010[i * 2] = D_800C9334;
                D_800C9334 += 0x320;
                D_800ED010[i * 2 + 1] = D_800C9334;
                D_800C9334 += 0x320;
                func_800AC548(i, arg0);

                D_800ED638[i * 2] = D_800C9334;
                D_800C9334 += 0x410;
                D_800ED638[i * 2 + 1] = D_800C9334;
                D_800C9334 += 0x410;
                func_800ACB0C(i, arg0);

                if (D_800EC0F8[i] == 1) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            D_800ED778[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x7D0;
                        }
                    }
                    func_800ADA1C(i, arg0);
                } else if (D_800EC0F8[i] == 2) {
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 2; k++) {
                            D_800ED750[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x7D0;
                        }
                    }
                    func_800ADBC4(i, arg0, 0x32);
                    for (j = 0; j < 2; j++) {
                        for (k = 0; k < 5; k++) {
                            D_800ECF98[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                            D_800C9334 += 0x258;
                        }
                    }
                    func_800AD4AC(i, arg0);
                }
            }
        } else if (D_800ECF30[i] == 2 || D_800ECF30[i] == 4) {
            D_800ECFF8[i * 2] = D_800C9334;
            D_800C9334 += 0x410;
            D_800ECFF8[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x410;
            func_800ACD94(i, arg0);

            D_800ECA18[i * 2] = D_800C9334;
            D_800C9334 += 0x280;
            D_800ECA18[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x280;
            func_800AD01C(i, arg0);

            D_800ECA28[i * 2] = D_800C9334;
            D_800C9334 += 0x280;
            D_800ECA28[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0x280;
            func_800AD190(i, arg0);

            D_800ED690[i * 2] = D_800C9334;
            D_800C9334 += 0xC8;
            D_800ED690[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0xC8;
            func_800ADED4(i, arg0);

            if (D_800EC0F8[i] == 0) {
                if (D_800ECF30[i] == 2) {
                    func_800AEB04(i, arg0);
                } else {
                    D_800CB810[i * 2] = (POLY_FT4 *)D_800C9334;
                    D_800C9334 += 0x500;
                    D_800CB810[i * 2 + 1] = (POLY_FT4 *)D_800C9334;
                    D_800C9334 += 0x500;
                    POLY_FILL(D_800CB810, i, 0x20, 0x3C1C, 0x27);
                }
            } else if (D_800EC0F8[i] == 1) {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        D_800ED778[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                        D_800C9334 += 0x7D0;
                    }
                }
                func_800ADA1C(i, arg0);
                if (D_800ECF30[i] == 2) {
                    func_800AEE30(i, arg0);
                } else {
                    D_800CB810[i * 2] = (POLY_FT4 *)D_800C9334;
                    D_800C9334 += 0x500;
                    D_800CB810[i * 2 + 1] = (POLY_FT4 *)D_800C9334;
                    D_800C9334 += 0x500;
                    POLY_FILL(D_800CB810, i, 0x20, 0x3CDC, 0x29);
                }
            } else {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        D_800ED750[i * 2 + j][k] = (POLY_FT4 *)D_800C9334;
                        D_800C9334 += 0x28;
                    }
                }
                func_800ADBC4(i, arg0, 1);
                if (D_800ECF30[i] == 2) {
                    func_800AF0EC(i, arg0);
                } else {
                    func_800B05DC(i, arg0);
                }
            }
        } else {
            D_800ED690[i * 2] = D_800C9334;
            D_800C9334 += 0xC8;
            D_800ED690[i * 2 + 1] = D_800C9334;
            D_800C9334 += 0xC8;
            func_800ADED4(i, arg0);

            if (D_800EC0F8[i] == 0) {
                func_800AE240(i, arg0);
                func_800AF640(i, arg0);
            } else if (D_800EC0F8[i] == 1) {
                func_800AE380(i, arg0);
                func_800AF8DC(i, arg0);
            } else {
                func_800AE5E4(i, arg0);
                func_800AFB78(i, arg0);
            }
        }
    }
}

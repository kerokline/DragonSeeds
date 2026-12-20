// 25 aligned (331 raw, 6-insn length gap) differences, first: retail sets j (s2) = 0 at entry and copies it to side (s4) and i (s1); ours drops the j init. Then w layout, col[i] addressing, store order.
#include "sm.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 pad1;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u16 pad2;
} POLY_FT4;


/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8001B490(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035440(void *arg0, void *arg1, s32 arg2);
u16 func_80049940(s32 arg0, s32 arg1);
void func_800499C0(POLY_FT4 *arg0, s32 arg1);
void func_80049A20(POLY_FT4 *arg0);

extern u8 D_80100BE5;
extern s16 D_8010D978[];
extern s16 D_8010DA78[];
extern s16 D_8010DA68;
extern s16 D_8010DA8C;
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800D6158 */
s32 func_800D6158(void) {
    POLY_FT4 p;
    u8 col[4][3] = {{0x40, 0, 0}, {0, 0x40, 0}, {0, 0, 0x40}, {0x40, 0x40, 0x30}};
    s16 j = 0;
    s16 side = 0;
    s16 i;
    s16 x;
    s16 y;
    s16 w;
    s32 r;
    s32 t;

    if (D_80100BE5 == 0) {
        D_80100BE5 = 1;
        func_8001AD7C(0x21, 0x280, 0x100, 0, 0x1F4);
        func_80049A20(&p);
        func_800499C0(&p, 0);
        for (i = 0; i < 120; i++) {
            r = func_800149F4(0x29);
            D_8010D978[i] = r + 0x45;
            if (D_8010D978[i] >= 100) {
                D_8010D978[i] = r + 2;
            } else if (D_8010D978[i] >= 0x5F) {
                D_8010D978[i] = 0;
            }
        }
        D_8010DA78[0] = 0;
        for (i = 1; i < 10; i++) {
            D_8010DA78[i] = D_8010DA78[i - 1] + func_800149F4(6) + 10;
        }
        D_8010DA68 = 0;
        D_8010DA8C = 0;
    }
    if (D_80092170[6].unk14 > 0x20) {
        D_80092170[6].unk14 -= 8;
        D_80092170[6].unk15 -= 8;
        D_80092170[6].unk16 -= 8;
    }
    D_8010DA8C++;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 24; j++) {
            p.r0 = col[i][0];
            p.g0 = col[i][1];
            p.b0 = col[i][2];
            p.u1 = 0x10;
            p.v2 = 0x10;
            p.u3 = 0x10;
            p.v3 = 0x10;
            p.u0 = 0;
            p.v0 = 0;
            p.v1 = 0;
            p.u2 = 0;
            p.tpage = 0x1A;
            p.clut = func_80049940(0, 0x1F4);
            x = i * 16 + (s16)(j * 24 + 0x60) + (s16)(D_8010DA8C - 0xA0);
            y = D_8010DA8C + (s16)(j * 24 + 0x10 - i * 16) - 0xF8;
            for (;;) {
                if (x < -0x20) {
                    t = x + 0xA0;
                    x = 0x60 - t;
                    side = 1;
                } else if (x > 0x20) {
                    t = x + 0xA0;
                    x = 0xE0 - t;
                    side = 0;
                } else {
                    break;
                }
            }
            if (side == 0) {
                if (x > 0) {
                    w = (0x20 - x) / 8;
                } else {
                    w = (x + 0x20) / 8;
                }
            } else {
                if (x > 0) {
                    w = (x - 0x20) / 8;
                } else {
                    w = (-0x20 - x) / 8;
                }
            }
            p.y0 = p.y1 = y;
            p.x1 = p.x3 = x + 0x10 + w;
            p.x0 = p.x2 = x;
            p.y2 = p.y3 = y + 0x10 + w;
            func_80035440(&p, D_8008A7B0[D_800972FC], side);
        }
    }
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < D_8010DA68; i++) {
        for (j = 0; j < 6; j++) {
            if (i >= D_8010DA78[j] && i < D_8010DA78[j + 1]) {
                func_8001B490(D_8010D978[i], (i - D_8010DA78[j]) * 10 + 0x50, j * 32 + 0x20, 2);
            }
        }
    }
    if (j >= 120) {
        return 1;
    }
    D_8010DA68++;
    return 0;
}

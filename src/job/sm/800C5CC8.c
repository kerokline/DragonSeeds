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

typedef struct {
    /* 0x000 */ u8 unk0[0x200];
    /* 0x200 */ s16 unk200[0x92];
    /* 0x324 */ s16 unk324[0x14];
    /* 0x34C */ s16 unk34C[8];
} Unk84350;

/* Functions in the US exe that are not named yet. */
void func_8001B490(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035440(void *arg0, void *arg1, s32 arg2);
u16 func_80049900(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u16 func_80049940(s32 arg0, s32 arg1);
void func_800499C0(POLY_FT4 *arg0, s32 arg1);
void func_800499F0(POLY_FT4 *arg0, s32 arg1);
void func_80049A20(POLY_FT4 *arg0);

void func_800C6134(s32 arg0, s32 arg1, s32 arg2);

extern s16 D_8010D320;
extern u8 D_8010D300;
extern Unk84350 D_80084350;
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800C5CC8 */
void func_800C5CC8(s32 arg0) {
    POLY_FT4 p;
    s16 i;
    s16 j;
    s16 n = 10;

    func_80049A20(&p);
    func_800499C0(&p, 0);
    func_800499F0(&p, 0);
    p.r0 = 0x80;
    p.g0 = 0x80;
    p.b0 = 0x80;
    p.u0 = 0;
    p.v0 = 0;
    p.u1 = 0x90;
    p.v1 = 0;
    p.u2 = 0;
    p.v2 = 0x80;
    p.u3 = 0x90;
    p.v3 = 0x80;
    p.tpage = func_80049900(1, 0, 0x240, 0x100);
    p.clut = func_80049940(0x2C0, 0x1F8);
    p.x0 = -0x48 - D_8010D320 / 2;
    p.y0 = -0x40 - D_8010D320 / 2;
    p.x1 = (s16)((D_8010D320 + 0x80) * 0x90 / 128 - 0x48) - D_8010D320 / 2;
    p.y1 = -0x40 - D_8010D320 / 2;
    p.x2 = -0x48 - D_8010D320 / 2;
    p.y2 = (s16)(D_8010D320 + 0x40) - D_8010D320 / 2;
    p.x3 = (s16)((D_8010D320 + 0x80) * 0x90 / 128 - 0x48) - D_8010D320 / 2;
    p.y3 = (s16)(D_8010D320 + 0x40) - D_8010D320 / 2;
    func_80035440(&p, D_8008A7D8[D_800972FC], 0);
    if (D_8010D320 != 0) {
        return;
    }
    while (D_80084350.unk324[n] == 0) {
        n--;
    }
    func_8001B834(0, 0x1E, 0x60, 0x1E, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 10; i++) {
        if (i >= (s32)((u32)(arg0 & 0xFF) >> 3)) {
            break;
        }
        func_8001B490(D_80084350.unk324[i], (s16)(p.x0 + (s16)(i * 8 + 0x40) - n * 4 + 0xA8),
                      (s16)(p.y0 + 0x90), 1);
    }
    func_8001B834(0, D_8010D300, D_8010D300, D_8010D300, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        if (i >= ((s32)((u32)(arg0 & 0xFF) >> 3)) - 12) {
            break;
        }
        for (j = 0; j < 2; j++) {
            func_800C6134(D_80084350.unk34C[i * 2 + j + 1], (s16)(p.x0 + j * 68 + 0xD8),
                          (s16)(p.y0 + (s16)(i * 20 + 0x28) + 0x78));
        }
    }
    for (n = 10; D_80084350.unk200[n] == 0; n--) {
    }
    func_8001B834(0, 0x60, 0x1E, 0x1E, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 10; i++) {
        if (i >= ((s32)((u32)(arg0 & 0xFF) >> 3)) - 16) {
            break;
        }
        func_8001B490(D_80084350.unk200[i], (s16)(p.x0 + (s16)(i * 8 + 0x40) - n * 4 + 0xA8),
                      (s16)(p.y0 + 0xE0), 1);
    }
}

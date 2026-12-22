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

/* A PsyQ POLY_GT4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

u16 func_80049900(s32 tp, s32 abr, s32 x, s32 y);
u16 func_80049940(s32 x, s32 y);
void func_800499C0(void *p, s32 abe);
void func_80049A20(POLY_FT4 *p);
void func_80049A60(POLY_GT4 *p);

extern POLY_GT4 D_800F06B8[2][441];
extern POLY_FT4 D_800EE100[2][5];
extern POLY_FT4 D_800EE290[2][10];
extern s32 gArenaId;

/* US 0x800BF2E0 */
void Battle_InitArenaPolys(void) {
    s32 i;
    s32 j;
    s32 k;
    u16 tpage;
    u16 clut;
    u16 clut2;
    POLY_GT4 *g;
    POLY_FT4 *p;

    tpage = func_80049900(0, 0, 0x1C0, 0x100);
    clut = func_80049940(0x1C0, 0x1F1);
    clut2 = func_80049940(0x1C0, 0x1F2);
    for (j = 0; j < 2; j++) {
        g = D_800F06B8[j];
        for (k = 0; k < 220; k++) {
            func_80049A60(g);
            g->clut = clut;
            g->tpage = tpage;
            g->u0 = 0;
            g->v0 = 0;
            g->u1 = 0x3F;
            g->v1 = 0;
            g->u2 = 0;
            g->v2 = 0x3F;
            g->u3 = 0x3F;
            g->v3 = 0x3F;
            func_800499C0(g, 0);
            g++;
            func_80049A60(g);
            g->u0 = 0x40;
            g->u1 = 0x7F;
            g->u2 = 0x40;
            g->clut = clut2;
            g->tpage = tpage;
            g->v0 = 0;
            g->v1 = 0;
            g->v2 = 0x3F;
            g->u3 = 0x7F;
            g->v3 = 0x3F;
            func_800499C0(g, 0);
            g++;
        }
    }
    clut = func_80049940(0x300, 0xF1);
    for (i = 0; i < 2; i++) {
        tpage = func_80049900(1, 0, 0x300, 0);
        p = D_800EE100[i];
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 2; j++) {
                func_80049A20(p);
                p->clut = clut;
                p->tpage = tpage;
                func_800499C0(p, 0);
                p += 2;
            }
            tpage = func_80049900(1, 0, 0x380, 0);
            p = D_800EE100[i];
            p++;
        }
    }
    switch (gArenaId) {
    case 1:
        for (i = 0; i < 2; i++) {
            p = D_800EE290[i];
            tpage = func_80049900(0, 0, 0x1C0, 0x100);
            clut = func_80049940(0x1C0, 0x1F5);
            for (k = 0; k < 2; k++) {
                for (j = 0; j < 2; j++) {
                    func_80049A20(p);
                    p->clut = clut;
                    p->tpage = tpage;
                    func_800499C0(p, 0);
                    p += 2;
                }
                tpage = func_80049900(0, 0, 0x200, 0x100);
                p = D_800EE290[i];
                p++;
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            tpage = func_80049900(0, 0, 0x240, 0x100);
            p = D_800EE290[i];
            clut = func_80049940(0x1C0, 0x1F9);
            for (k = 0; k < 2; k++) {
                for (j = 0; j < 2; j++) {
                    func_80049A20(p);
                    p->clut = clut;
                    p->tpage = tpage;
                    func_800499C0(p, 0);
                    p += 2;
                }
                tpage = func_80049900(0, 0, 0x280, 0x100);
                p = D_800EE290[i];
                p++;
            }
            p = D_800EE290[i];
            p += 4;
            tpage = func_80049900(0, 0, 0x240, 0x100);
            clut = func_80049940(0x1C0, 0x1F8);
            for (j = 0; j < 2; j++) {
                func_80049A20(p);
                p->clut = clut;
                p->tpage = tpage;
                func_800499C0(p, 0);
                p++;
                tpage = func_80049900(0, 0, 0x280, 0x100);
            }
        }
        break;
    }
}

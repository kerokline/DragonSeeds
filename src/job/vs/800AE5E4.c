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
    s16 x, y, z, pad;
} Vec16;

typedef struct {
    u32 uv0clut;
    u32 uv1tpage;
    u16 uv2;
    u16 uv3;
} Struct_800C4A0C;

void Fx_MakeRingLevel(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_800341A0(s32 arg0);
s32 func_800340D0(s32 arg0);

extern u8 *gFxPrimAlloc;
extern u8 D_800C9410[];
extern Vec16 D_800C9360[];
extern POLY_FT4 *D_800C93E0[];
extern POLY_FT4 *D_800C93F0[];
extern POLY_FT4 *D_800C9400[];
extern Struct_800C4A0C D_800C4A0C;

/* US 0x800AE5E4 */
void Fx_InitChargeStorm10(s32 arg0) {
    s16 i;
    s16 j;
    s16 k;
    s16 idx;
    s32 n;
    s32 h;
    s32 r0;
    s32 r1;
    s32 y;
    u8 *base;
    POLY_FT4 *p;
    Struct_800C4A0C *q;
    POLY_FT4 *r;

    base = gFxPrimAlloc;
    gFxPrimAlloc = base + 0x3700;
    Fx_MakeRingLevel(D_800C9410, 0x960, 0x7D0, 0x190, 8);
    /* The scales live in variables: retail multiplies by a register and
       does not fold h / 4. */
    r0 = 1000;
    r1 = 1100;
    j = 0;
    h = 600;
    for (; j < 8; j++) {
        D_800C9360[j * 2].x = r0 * func_800341A0(j << 8) / 4096;
        D_800C9360[j * 2].z = r0 * func_800340D0(j << 8) / 4096;
        y = (9 - j) * h / 9;
        D_800C9360[j * 2].y = y;
        D_800C9360[j * 2 | 1].x = r1 * func_800341A0(j << 8) / 4096;
        D_800C9360[j * 2 | 1].z = r1 * func_800340D0(j << 8) / 4096;
        D_800C9360[j * 2 | 1].y = j * h / 9 + h / 4 + y;
    }
    for (i = 0; i < 2; i++) {
        idx = arg0 * 2 + i;
        D_800C93E0[idx] = (POLY_FT4 *)(base + (i * 0x280 + 0x2D00));
        D_800C93F0[idx] = (POLY_FT4 *)(base + (i * 0x140 + 0x2800));
        D_800C9400[idx] = (POLY_FT4 *)(base + i * 0xA00);
        for (k = 0; k < 8; k++) {
            for (j = 0; j < 7; j++) {
                p = &D_800C9400[idx][j + k * 8];
                p->clut = 0x3C5E;
                p->tpage = 0x2A;
                p->tag = 0x09000000;
                p->code = 0x2E;
                p->u0 = j * 8 + 0x40;
                p->v0 = 0x84;
                p->u1 = j * 8 + 0x48;
                p->v1 = 0x84;
                p->u2 = j * 8 + 0x40;
                p->v2 = 0xBF;
                p->u3 = j * 8 + 0x48;
                p->v3 = 0xBF;
            }
        }
        for (j = 0; j < 8; j++) {
            p = &D_800C93F0[idx][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        r = D_800C93E0[idx];
        q = &D_800C4A0C;
        for (n = 0; n < 16; n++, r++) {
            r->tag = 0x09000000;
            r->code = 0x2E;
            *(u32 *)&r->u0 = q->uv0clut;
            *(u32 *)&r->u1 = q->uv1tpage;
            *(u16 *)&r->u2 = q->uv2;
            *(u16 *)&r->u3 = q->uv3;
        }
    }
}

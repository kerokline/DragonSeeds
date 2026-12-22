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

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C4A00;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void Fx_MakeRingLevel(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

extern u8 *gFxPrimAlloc;
extern SVECTOR D_800C9490[];
extern SVECTOR D_800C9510[];
extern POLY_GT4 *D_800C9610[];
extern POLY_FT4 *D_800C9620[];
extern POLY_FT4 *D_800C9630[];
extern Struct_800C4A00 D_800C4A00;
extern Struct_800C4A00 D_800C49F4;

/* US 0x800AE380 */
void Fx_InitChargeAqua10(s32 arg0) {
    u8 *base;
    s16 i;
    s16 k;
    s32 j;
    s32 j2;
    s16 m;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    POLY_GT4 *g;
    Struct_800C4A00 *src;
    Struct_800C4A00 *src2;

    base = gFxPrimAlloc;
    gFxPrimAlloc = base + 0x2120;
    Fx_MakeRingLevel(D_800C9490, 600, 500, 400, 8);
    Fx_MakeRingLevel(D_800C9510, 600, 300, 0, 16);
    for (i = 0; i < 2; i++) {
        k = i + arg0 * 2;
        D_800C9610[k] = (POLY_GT4 *)(base + i * 0x208);
        D_800C9620[k] = (POLY_FT4 *)(base + 0x820 + i * 0x500);
        D_800C9630[k] = (POLY_FT4 *)(base + 0x1C20 + i * 0x140);
        src = &D_800C4A00;
        for (p = D_800C9630[k], j = 0; j < 8; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = D_800C9620[k];
        src2 = &D_800C49F4;
        for (j2 = 0; j2 < 32; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
        for (m = 0; m < 10; m++) {
            g = &D_800C9610[k][m];
            g->tag = 0x0C000000;
            g->code = 0x3E;
            *(u32 *)&g->u0 = 0x3F9CE140;
            *(u32 *)&g->u1 = 0x27EF40;
            *(u16 *)&g->u2 = 0xE100;
            *(u16 *)&g->u3 = 0xEF00;
        }
    }
}

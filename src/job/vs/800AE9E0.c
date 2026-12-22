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

extern u8 *gFxPrimAlloc;
extern POLY_FT4 *D_800CB800[];
extern POLY_FT4 *D_800CB810[];

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C4A18;

void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

extern SVECTOR D_800C9800[];
extern POLY_FT4 *D_800C9900[];
extern Struct_800C4A18 D_800C4A18;

/* US 0x800AE9E0 */
void Fx_InitShotRings(s32 arg0) {
    POLY_FT4 *p;
    POLY_FT4 *p2;
    Struct_800C4A18 *src;
    Struct_800C4A18 *src2;
    s32 i;

    Fx_MakeRingUpright(D_800C9800, 400, 300, -200, 16);
    src = &D_800C4A18;
    for (i = 0, p = D_800C9900[arg0 * 2]; i < 48; i++, p++) {
        p->tag = 0x09000000;
        p->code = 0x2E;
        *(u32 *)&p->u0 = src->unk0;
        *(u32 *)&p->u1 = src->unk4;
        *(u16 *)&p->u2 = src->unk8;
        *(u16 *)&p->u3 = src->unkA;
    }
    p2 = D_800C9900[arg0 * 2 + 1];
    src2 = &D_800C4A18;
    for (i = 0; i < 48; i++, p2++) {
        p2->tag = 0x09000000;
        p2->code = 0x2E;
        *(u32 *)&p2->u0 = src2->unk0;
        *(u32 *)&p2->u1 = src2->unk4;
        *(u16 *)&p2->u2 = src2->unk8;
        *(u16 *)&p2->u3 = src2->unkA;
    }
}

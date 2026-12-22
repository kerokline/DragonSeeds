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
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C4A00;

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#ifdef VERSION_JP
typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C4A18;

extern SVECTOR D_800C9800[];
extern u8 *D_800C9900[];
extern Struct_800C4A18 D_800C4A18;

/* JP: US 0x800AE9E0 has no JP twin. Its body is inlined here. */
static inline void Fx_InitShotRings(s32 arg0) {
    POLY_FT4 *p;
    POLY_FT4 *p2;
    Struct_800C4A18 *src;
    Struct_800C4A18 *src2;
    s32 i;

    Fx_MakeRingUpright(D_800C9800, 400, 300, -200, 16);
    src = &D_800C4A18;
    for (i = 0, p = (POLY_FT4 *)D_800C9900[arg0 * 2]; i < 48; i++, p++) {
        p->tag = 0x09000000;
        p->code = 0x2E;
        *(u32 *)&p->u0 = src->unk0;
        *(u32 *)&p->u1 = src->unk4;
        *(u16 *)&p->u2 = src->unk8;
        *(u16 *)&p->u3 = src->unkA;
    }
    p2 = (POLY_FT4 *)D_800C9900[arg0 * 2 + 1];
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
#else
void Fx_InitShotRings(s32 arg0);
#endif
void Fx_LoadMeshFlat(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

extern u8 *gFxPrimAlloc;
extern u8 *D_800CAFC0[];
extern POLY_FT4 *D_800CA350[];
extern u8 *D_800CA360[];
extern POLY_FT4 *D_800CA380[];
extern u8 *D_800C9900[];
extern SVECTOR D_800CAB10[];
extern SVECTOR D_800CAC10[];
extern SVECTOR D_800CA690[];
extern u8 D_800CAD10[];
extern u8 D_800CAD20[];
extern u8 D_800CAE30[];
extern u8 D_800CAE40[];
extern Struct_800C4A00 D_800C4A00;
extern Struct_800C4A00 D_800C4A48;

/* US 0x800AEE30 */
void Fx_InitShotAquaLarge(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 k;
    u8 *base;
    u8 *q;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    s32 j2;
    Struct_800C4A00 *src;
    Struct_800C4A00 *src2;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        D_800CAFC0[k] = base + i * 0x800;
        q = base + 0x1000 + i * 0x280;
        D_800CA350[k] = (POLY_FT4 *)q;
        D_800CA360[k] = q + 0x140;
        D_800CA380[k] = (POLY_FT4 *)(base + 0x1500 + i * 0x140);
        D_800C9900[k] = base + 0x1780 + i * 0x780;
    }
    gFxPrimAlloc += 0x2680;
    Fx_MakeRingUpright(D_800CAB10, 500, 150, -320, 8);
    Fx_MakeRingUpright(D_800CAC10, 500, 150, -824, 8);
    Fx_MakeRingUpright(D_800CA690, 40, 40, 0x1000, 8);
    Fx_InitShotRings(arg0);
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x5D08, D_800CAD10, D_800CAD20, D_800CAE30, D_800CAE40,
                      D_800CAFC0[k], 0, 0, 0);
        src = &D_800C4A00;
        for (j = 0, p = D_800CA350[k]; j < 16; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = D_800CA380[k];
        src2 = &D_800C4A48;
        for (j2 = 0; j2 < 8; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
    }
}

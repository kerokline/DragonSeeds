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
} Struct_800C49DC;

#ifdef VERSION_JP
/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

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
void Fx_LoadMeshShaded(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

extern u8 *gFxPrimAlloc;
extern u8 *D_800C9B70[];
extern u8 *D_800C9D10[];
extern u8 *D_800CA0A0[];
extern u8 *D_800CA340[];
extern POLY_FT4 *D_800CB800[];
extern u8 *D_800C9900[];
extern POLY_FT4 *D_800C9910[];
extern u8 D_800C9920[];
extern u8 D_800C9930[];
extern u8 D_800C9B00[];
extern u8 D_800C9B10[];
extern u8 D_800C9B80[];
extern u8 D_800C9B90[];
extern u8 D_800C9D20[];
extern u8 D_800C9D30[];
extern u8 D_800CA038[];
extern u8 D_800CA040[];
extern u8 D_800CA0B0[];
extern u8 D_800CA0C0[];
extern Struct_800C49DC D_800C49DC;

/* US 0x800AFB78 */
void Fx_InitShotStorm10(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 k;
    u8 *base;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    s32 j2;
    Struct_800C49DC *src;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        D_800C9B70[k] = base + i * 0x200;
        D_800C9D10[k] = base + 0x400 + i * 0x780;
        D_800CA0A0[k] = base + 0x1300 + i * 0x280;
        D_800CA340[k] = base + 0x1800 + i * 0x1040;
        D_800CB800[k] = (POLY_FT4 *)(base + 0x3880 + i * 0x438);
        D_800C9900[k] = base + 0x40F0 + i * 0x780;
        D_800C9910[k] = (POLY_FT4 *)(base + 0x4FF0 + i * 0x28);
    }
    gFxPrimAlloc += 0x5040;
    Fx_InitShotRings(arg0);
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x9FA4, D_800C9920, D_800C9930, D_800C9B00, D_800C9B10,
                      D_800C9B70[k], D_800C9B80, D_800C9B90, D_800C9D10[k]);
        Fx_LoadMeshShaded(arg1 + 0x8A94, D_800C9D20, D_800C9D30, D_800CA038, D_800CA040,
                      D_800CA0A0[k], D_800CA0B0, D_800CA0C0, D_800CA340[k]);
        for (j = 0; j < 27; j++) {
            p = &D_800CB800[k][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        p2 = D_800C9910[k];
        src = &D_800C49DC;
        for (j2 = 0; j2 < 1; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src->unk0;
            *(u32 *)&p2->u1 = src->unk4;
            *(u16 *)&p2->u2 = src->unk8;
            *(u16 *)&p2->u3 = src->unkA;
        }
    }
}

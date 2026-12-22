#include "common.h"

/* A PsyQ POLY_FT3 (libgpu.h layout). */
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
} POLY_FT3;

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

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void Fx_LoadMeshFlat(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

extern u8 *gFxPrimAlloc;
extern u8 *D_800CB220[];
extern u8 *D_800CB3C0[];
extern POLY_FT3 *D_800CB650[];
extern POLY_FT4 *D_800CB7F0[];
extern POLY_FT4 *D_800CA380[];
extern u8 *D_800C9900[];
extern POLY_FT4 *D_800CB800[];
extern SVECTOR D_800CA690[];
extern SVECTOR D_800CB3E0[];
extern s16 D_800C6D30[];
extern s16 D_800C6D28[];
extern s16 D_800CB3D0;
extern s16 D_800CB5E8;
extern s16 D_800CB660;
extern s16 D_800CB5F0[][3];
extern s16 D_800CB670[][4];
extern u8 D_800CAFD0[];
extern u8 D_800CAFE0[];
extern u8 D_800CB1B0[];
extern u8 D_800CB1C0[];
extern u8 D_800CB230[];
extern u8 D_800CB240[];
extern Struct_800C4A18 D_800C4A18;
extern Struct_800C4A18 D_800C4A54;

#ifdef VERSION_JP
extern SVECTOR D_800C9800[];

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

/* US 0x800AF0EC */
void Fx_InitShotStormLarge(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 *base;
    SVECTOR *v;
    SVECTOR *vt;
    s32 n;
    s32 t;
    POLY_FT3 *p3;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    POLY_FT4 *p4;
    Struct_800C4A18 *src;
    Struct_800C4A18 *src2;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        D_800CB220[k] = base + i * 0x200;
        D_800CB3C0[k] = base + 0x400 + i * 0x780;
        D_800CB650[k] = (POLY_FT3 *)(base + 0x1300 + i * 0x200);
        D_800CB7F0[k] = (POLY_FT4 *)(base + 0x1700 + i * 0x780);
        D_800CA380[k] = (POLY_FT4 *)(base + 0x2600 + i * 0x140);
        D_800C9900[k] = base + 0x2880 + i * 0x780;
        D_800CB800[k] = (POLY_FT4 *)(base + 0x3780 + i * 0x280);
    }
    gFxPrimAlloc += 0x4180;
    Fx_InitShotRings(arg0);
    Fx_MakeRingUpright(D_800CA690, 40, 40, 0x1000, 8);
    vt = D_800CB3E0;
    vt->vx = 0;
    vt->vy = 0;
    vt->vz = 0x6C;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            t = D_800C6D30[i] * func_800340D0(j << 8);
            n = i * 16 + j + 1;
            v = &D_800CB3E0[n];
            v->vx = t / 4096;
            v->vy = D_800C6D30[i] * func_800341A0(j << 8) / 4096;
            v->vz = D_800C6D28[i];
        }
    }
    D_800CB3D0 = 0x41;
    D_800CB5E8 = 0x10;
    D_800CB660 = 0x30;
    for (i = 0; i < 16; i++) {
        D_800CB5F0[i][2] = ((i + 1) & 0xF) + 1;
        D_800CB5F0[i][0] = 0;
        D_800CB5F0[i][1] = i + 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            D_800CB670[i * 16 + j][0] = i * 16 + j + 1;
            D_800CB670[i * 16 + j][1] = i * 16 + ((j + 1) & 0xF) + 1;
            D_800CB670[i * 16 + j][2] = (i + 1) * 16 + j + 1;
            D_800CB670[i * 16 + j][3] = (i + 1) * 16 + ((j + 1) & 0xF) + 1;
        }
    }
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x7CEE, D_800CAFD0, D_800CAFE0, D_800CB1B0, D_800CB1C0,
                      D_800CB220[k], D_800CB230, D_800CB240, D_800CB3C0[k]);
        for (j = 0; j < 16; j++) {
            p3 = &D_800CB650[k][j];
            p3->tag = 0x07000000;
            p3->clut = 0x3FDD;
            p3->code = 0x26;
            p3->tpage = 0x2A;
            *(u16 *)&p3->u0 = 0xBEE0;
            *(u16 *)&p3->u1 = 0x88C8;
            *(u16 *)&p3->u2 = 0x88F7;
        }
        p = D_800CB7F0[k];
        src = &D_800C4A18;
        for (m = 0; m < 48; m++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = D_800CA380[k];
        src2 = &D_800C4A54;
        for (m = 0; m < 8; m++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
        for (j = 0; j < 16; j++) {
            p4 = &D_800CB800[k][j];
            p4->tag = 0x09000000;
            p4->clut = 0x3CDE;
            p4->code = 0x2E;
            p4->tpage = 0x29;
        }
    }
}

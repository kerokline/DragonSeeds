#include "common.h"
#include "gte.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 vx;
    s16 vy;
} DVECTOR;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    s32 code;
    s16 x0;
    s16 y0;
    s32 uv0;
    s16 x1;
    s16 y1;
    s32 uv1;
    s16 x2;
    s16 y2;
    s32 uv2;
    s16 x3;
    s16 y3;
    s32 uv3;
} Prim_800B0918;

typedef struct {
    s32 unk0;
    P_TAG *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

extern Struct_8005AC80 D_8005AC80[];
extern s16 D_800972FC[];

/* US 0x800B0918 */
void func_800B0918(SVECTOR *arg0, Prim_800B0918 *arg1, s32 arg2) {
    DVECTOR sxy[32];
    s32 sz[32];
    s32 i;
    s32 z;
    s32 n;
    Prim_800B0918 *p;
    Struct_8005AC80 *ot;

    for (i = 0; i < 29; i += 3) {
        gte_ldv3c(&arg0[i]);
        gte_rtpt();
        gte_stsxy3c(&sxy[i]);
        gte_stsz3c(&sz[i]);
    }
    for (i = 30; i < 32; i++) {
        gte_ldv0(&arg0[i]);
        gte_rtps();
        gte_stsxy(&sxy[i]);
        gte_stsz(&sz[i]);
    }

    for (i = 0; i < 16; i++) {
        p = &arg1[i];
        p->x0 = sxy[i * 2].vx;
        p->y0 = sxy[i * 2].vy;
        p->x2 = sxy[i * 2 + 1].vx;
        p->y2 = sxy[i * 2 + 1].vy;
        z = sz[i * 2] + sz[i * 2 + 1];
        if (i != 15) {
            p->x1 = sxy[i * 2 + 2].vx;
            p->y1 = sxy[i * 2 + 2].vy;
            p->x3 = sxy[i * 2 + 3].vx;
            p->y3 = sxy[i * 2 + 3].vy;
            z += sz[i * 2 + 2] + sz[i * 2 + 3];
        } else {
            p->x1 = sxy[0].vx;
            p->y1 = sxy[0].vy;
            p->x3 = sxy[1].vx;
            p->y3 = sxy[1].vy;
            z += sz[0] + sz[1];
        }
        p->code = arg2;
        n = z >> 8;
        if ((u32)n < 0x400) {
            ot = &D_8005AC80[D_800972FC[0]];
            p->tag.addr = ot->unk4[n].addr;
            ot->unk4[n].addr = (u32)p;
        }
    }
}

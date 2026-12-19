#include "common.h"
#include "gte.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    s32 xy0;
    s32 pad0;
    s32 xy1;
    s32 pad1;
    s32 xy2;
    s32 pad2;
} Prim3;

typedef struct {
    P_TAG tag;
    u32 code;
    s32 xy0;
    s32 pad0;
    s32 xy1;
    s32 pad1;
    s32 xy2;
    s32 pad2;
    s32 xy3;
    s32 pad3;
} Prim4;

typedef struct {
    s32 unk0;
    P_TAG *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

extern Struct_8005AC80 D_8005AC80[];
extern s16 D_800972FC[];


/* US 0x800B1114 */
void func_800B1114(s16 n, SVECTOR *v, s16 ntri, s16 (*tri)[3], Prim3 *tp, s16 nquad,
                   s16 (*quad)[4], Prim4 *qp, u8 r, u8 g, u8 b) {
    s16 i;
    s16 m;
    u32 c;
    s32 z;
    Prim4 *q;
    Struct_8005AC80 *ot;
    Struct_8005AC80 *ot2;
    s32 *SZ = (s32 *)0x1F800104;
    s32 *SXY;

    i = 0;
    SXY = (s32 *)0x1F800000;
    m = (s16)(n / 3) * 3;
    for (; i < m; i += 3) {
        gte_ldv3c(&v[i]);
        gte_rtpt();
        gte_stsxy3c(&SXY[i]);
        gte_stsz3c(&SZ[i]);
    }
    for (; i < n; i++) {
        gte_ldv0(&v[i]);
        gte_rtps();
        gte_stsxy(&SXY[i]);
        gte_stsz(&SZ[i]);
    }
    c = (b << 16) | (g << 8) | r;
    c |= 0x26000000;
    for (i = 0; i < ntri; i++) {
        tp[i].xy0 = SXY[tri[i][0]];
        tp[i].xy1 = SXY[tri[i][1]];
        tp[i].xy2 = SXY[tri[i][2]];
        z = (SZ[tri[i][0]] + SZ[tri[i][1]] + SZ[tri[i][2]]) / 3;
        z >>= 6;
        q = (Prim4 *)&tp[i];
        q->code = c;
        if ((u32)z < 0x400) {
            ot = &D_8005AC80[D_800972FC[0]];
            q->tag.addr = ot->unk4[z].addr;
            ot->unk4[z].addr = (u32)q;
        }
    }
    c &= 0xFFFFFF;
    c |= 0x2E000000;
    for (i = 0; i < nquad; i++) {
        qp[i].xy0 = SXY[quad[i][0]];
        qp[i].xy1 = SXY[quad[i][1]];
        qp[i].xy2 = SXY[quad[i][2]];
        qp[i].xy3 = SXY[quad[i][3]];
        z = (SZ[quad[i][0]] + SZ[quad[i][1]] + SZ[quad[i][2]] + SZ[quad[i][3]]) / 4;
        z >>= 6;
        qp[i].code = c;
        q = &qp[i];
        if ((u32)z < 0x400) {
            ot2 = &D_8005AC80[D_800972FC[0]];
            q->tag.addr = ot2->unk4[z].addr;
            ot2->unk4[z].addr = (u32)q;
        }
    }
}

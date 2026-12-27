#include "vs.h"
#include "gte.h"
#include "smooth.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

#define setaddr(_p0, _link) (((P_TAG *)(_p0))->addr = (_link))
#define getaddr(_p) (((P_TAG *)(_p))->addr)
#define addPrim(_ot, _p) setaddr(_p, getaddr(_ot)), setaddr(_ot, PS1_LINK(_p))

/* US 0x800B1114 */
void Fx_DrawMeshFlat(s16 n, SVECTOR *v, s16 ntri, s16 (*tri)[3], POLY_FT3 *tp, s16 nquad,
                   s16 (*quad)[4], POLY_FT4 *qp, u8 r, u8 g, u8 b) {
    s16 i;
    s16 m;
    u32 c;
    s32 z;
    POLY_FT4 *q;
    GsOT *ot;
    GsOT *ot2;
    s32 *SZ = (s32 *)PS1_ADDR(0x1F800104);
    s32 *SXY;

    i = 0;
    SXY = (s32 *)PS1_ADDR(0x1F800000);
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
        *(u32 *)&tp[i].x0 = SXY[tri[i][0]];
        *(u32 *)&tp[i].x1 = SXY[tri[i][1]];
        *(u32 *)&tp[i].x2 = SXY[tri[i][2]];
        z = (SZ[tri[i][0]] + SZ[tri[i][1]] + SZ[tri[i][2]]) / 3;
        z >>= 6;
        q = (POLY_FT4 *)&tp[i];
        *(u32 *)&q->r0 = c;
        if ((u32)z < 0x400) {
            ot = &gOt1[gActiveBuffer];
            addPrim(&ot->org[z], q);
            SMOOTH_PART(q, i, 0);
        }
    }
    c &= 0xFFFFFF;
    c |= 0x2E000000;
    for (i = 0; i < nquad; i++) {
        *(u32 *)&qp[i].x0 = SXY[quad[i][0]];
        *(u32 *)&qp[i].x1 = SXY[quad[i][1]];
        *(u32 *)&qp[i].x2 = SXY[quad[i][2]];
        *(u32 *)&qp[i].x3 = SXY[quad[i][3]];
        z = (SZ[quad[i][0]] + SZ[quad[i][1]] + SZ[quad[i][2]] + SZ[quad[i][3]]) / 4;
        z >>= 6;
        *(u32 *)&qp[i].r0 = c;
        q = &qp[i];
        if ((u32)z < 0x400) {
            ot2 = &gOt1[gActiveBuffer];
            addPrim(&ot2->org[z], q);
            SMOOTH_PART(q, 500 + i, 0);
        }
    }
}

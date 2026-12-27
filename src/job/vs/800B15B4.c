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

/* US 0x800B15B4 */
void Fx_DrawBeamMesh(s16 n, SVECTOR *verts, s16 ntri, s16 (*tri)[3], POLY_GT3 *tp, s16 nquad,
                   s16 (*quad)[4], POLY_GT4 *qp, u8 r, u8 g, u8 b, s32 h, s32 h2) {
    SVECTOR off;
    SVECTOR v0;
    SVECTOR buf[3];
    s32 i;
    s32 j;
    s32 z;
    u32 c;
    u32 black;
    GsOT *ot;
    GsOT *ot2;
    POLY_GT3 *p;
    POLY_GT4 *q;
    s16 (*t)[3];
    s16 (*u)[4];
    s32 *SZ;
    s32 *SXY;

    SZ = (s32 *)PS1_ADDR(0x1F800184);
    SXY = (s32 *)PS1_ADDR(0x1F800000);
    off.vx = 0;
    off.vy = 0;
    off.vz = -h;
    v0.vx = verts[0].vx;
    v0.vy = verts[0].vy;
    v0.vz = verts[0].vz + off.vz;
    gte_ldv0(&v0);
    gte_rtps();
    gte_stsxy(&SXY[0]);
    gte_stsz(&SZ[0]);
    for (i = 1; i < n; i += 3) {
        for (j = 0; j < 3; j++) {
            buf[j].vx = verts[i + j].vx + off.vx;
            buf[j].vy = verts[i + j].vy + off.vy;
            buf[j].vz = verts[i + j].vz + off.vz;
        }
        gte_ldv3c(buf);
        gte_rtpt();
        gte_stsxy3c(&SXY[i]);
        gte_stsz3c(&SZ[i]);
        i += 3;
        for (j = 0; j < 2; j++) {
            buf[j].vx = verts[i + j].vx + off.vx;
            buf[j].vy = verts[i + j].vy + off.vy;
            buf[j].vz = verts[i + j].vz + off.vz;
        }
        buf[2].vx = verts[i + 2].vx;
        buf[2].vy = verts[i + 2].vy;
        buf[2].vz = verts[i + 2].vz + h2;
        gte_ldv3c(buf);
        gte_rtpt();
        gte_stsxy3c(&SXY[i]);
        gte_stsz3c(&SZ[i]);
    }
    c = (b << 16) | (g << 8) | r;
    c |= 0x36000000;
    for (i = 0; i < ntri; i++) {
        p = &tp[i];
        t = &tri[i];
        *(u32 *)&p->x0 = SXY[(*t)[0]];
        *(u32 *)&p->x1 = SXY[(*t)[1]];
        *(u32 *)&p->x2 = SXY[(*t)[2]];
        z = (SZ[(*t)[0]] + SZ[(*t)[1]] + SZ[(*t)[2]]) / 3;
        z >>= 6;
        *(u32 *)&p->r0 = *(u32 *)&p->r1 = *(u32 *)&p->r2 = c;
        if ((u32)z < 0x400) {
            ot = &gOt1[gActiveBuffer];
            addPrim(&ot->org[z], p);
            SMOOTH_PART(p, i, 0);
        }
    }
    c &= 0xFFFFFF;
    c |= 0x3E000000;
    black = 0x3E000000;
    for (i = 0; i < nquad; i++) {
        q = &qp[i];
        u = &quad[i];
        *(u32 *)&q->x0 = SXY[(*u)[0]];
        *(u32 *)&q->x1 = SXY[(*u)[1]];
        *(u32 *)&q->x2 = SXY[(*u)[2]];
        *(u32 *)&q->x3 = SXY[(*u)[3]];
        z = (SZ[(*u)[0]] + SZ[(*u)[1]] + SZ[(*u)[2]] + SZ[(*u)[3]]) / 4;
        if (i % 5 == 4) {
            *(u32 *)&q->r0 = *(u32 *)&q->r1 = black;
            *(u32 *)&q->r2 = *(u32 *)&q->r3 = c;
        } else {
            *(u32 *)&q->r0 = *(u32 *)&q->r1 = *(u32 *)&q->r2 = *(u32 *)&q->r3 = c;
        }
        z >>= 6;
        if ((u32)z < 0x400) {
            ot2 = &gOt1[gActiveBuffer];
            addPrim(&ot2->org[z], q);
            SMOOTH_PART(q, 500 + i, 0);
        }
    }
}

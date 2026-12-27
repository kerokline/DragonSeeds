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

/* US 0x800B0918 */
void Fx_DrawRing16(SVECTOR *arg0, POLY_FT4 *arg1, s32 arg2) {
    DVECTOR sxy[32];
    s32 sz[32];
    s32 i;
    s32 z;
    s32 n;
    POLY_FT4 *p;
    GsOT *ot;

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
        *(u32 *)&p->r0 = arg2;
        n = z >> 8;
        if ((u32)n < 0x400) {
            ot = &gOt1[gActiveBuffer];
            addPrim(&ot->org[n], p);
            SMOOTH_PART(p, i, 0);
        }
    }
}

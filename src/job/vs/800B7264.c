#include "vs.h"
#include "gte.h"
#include "smooth.h"

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsSetLsMatrix(MATRIX *arg0);
void GsSortPoly(void *arg0, void *arg1, u16 arg2);

/* US 0x800B7264 */
void Fx_DrawCriticalArcs(s32 arg0) {
    DVECTOR sxy[16];
    s32 z[4];
    MATRIX m;
    POLY_GT4 p;
    SVECTOR sv[4];
    GsDOBJ2 *obj;
    s32 n;
    s16 br;
    s32 r1;
    s32 r2;
    s32 k;
    s32 i;
    s32 step;
    s32 start;
    s32 ang;
    s16 c;
    s16 s;
    s32 a;
    s16 t;
    s32 col;
    s32 sz;

    if (gFxOn[27][arg0] > 0) {
        gCriticalArcsFrame[arg0] = 0;
        gFxOn[27][arg0] = -1;
    }
    obj = gFighterModels[arg0];
    obj->coord2->coord = gIdentityMatrix;
    obj->coord2->coord.t[0] = gModelHitPos[arg0].vx;
    obj->coord2->coord.t[1] = gModelHitPos[arg0].vy;
    obj->coord2->coord.t[2] = gModelHitPos[arg0].vz;
    obj->coord2->flg = 0;
    GsGetLw(obj->coord2, &m);
    GsGetLs(obj->coord2, &m);
    GsSetLsMatrix(&m);
    p.tag = 0x0C000000;
    *(u32 *)&p.u1 = 0x2880BE;
    *(s16 *)&p.u2 = -0x4077;
    *(s16 *)&p.u3 = -0x404A;
    n = gCriticalArcsFrame[arg0];
    if (n < 6) {
        br = 0x7F;
        r1 = n * 150;
        r2 = n * 700 / 6;
    } else {
        br = (24 - n) * 127 / 18;
        r2 = (n - 6) * 200 / 18;
        r1 = r2 + 900;
        r2 = r2 + 700;
    }
    if (n < 12) {
        *(u32 *)&p.u0 = 0x3F5F8082;
    } else if (n < 18) {
        *(u32 *)&p.u0 = 0x3F9F8082;
    } else {
        *(u32 *)&p.u0 = 0x3FDF8082;
    }
    for (k = 0; k < 2; k++) {
        i = 0;
        if (k == 0) {
            step = 0x100;
            start = -0x200;
            sv[0].vx = sv[1].vx = sv[2].vx = sv[3].vx = 0;
            for (; i < 4; i++) {
                ang = (step << 1) * i + start;
                c = rcos(ang);
                s = rsin(ang);
                sv[0].vz = (r1 + r2) * c / 4096;
                sv[0].vy = (r1 + r2) * s / 4096;
                sv[1].vz = r1 * c / 4096;
                sv[1].vy = r1 * s / 4096;
                ang = step * (i * 2 + 1) + start;
                c = rcos(ang);
                s = rsin(ang);
                sv[2].vz = (r1 + r2) * c / 4096;
                sv[2].vy = (r1 + r2) * s / 4096;
                sv[3].vz = r1 * c / 4096;
                sv[3].vy = r1 * s / 4096;
                gte_ldv3c(sv);
                gte_rtpt();
                gte_stsxy3c(&sxy[i * 4]);
                gte_avsz3();
                gte_stsz(&z[i]);
                gte_ldv0(&sv[3]);
                gte_rtps();
                gte_stsxy(&sxy[i * 4 + 3]);
            }
        } else {
            step = 0x100;
            start = 0x480;
            sv[0].vy = sv[1].vy = sv[2].vy = sv[3].vy = 0;
            for (; i < 4; i++) {
                ang = (step << 1) * i + start;
                c = rcos(ang);
                s = rsin(ang);
                sv[0].vz = (r1 + r2) * c / 4096;
                sv[0].vx = (r1 + r2) * s / 4096;
                sv[1].vz = r1 * c / 4096;
                sv[1].vx = r1 * s / 4096;
                ang = step * (i * 2 + 1) + start;
                c = rcos(ang);
                s = rsin(ang);
                sv[2].vz = (r1 + r2) * c / 4096;
                sv[2].vx = (r1 + r2) * s / 4096;
                sv[3].vz = r1 * c / 4096;
                sv[3].vx = r1 * s / 4096;
                gte_ldv3c(sv);
                gte_rtpt();
                gte_stsxy3c(&sxy[i * 4]);
                gte_avsz3();
                gte_stsz(&z[i]);
                gte_ldv0(&sv[3]);
                gte_rtps();
                gte_stsxy(&sxy[i * 4 + 3]);
            }
        }
        for (i = 0; i < 7; i++) {
            p.x0 = sxy[i * 2].vx;
            p.y0 = sxy[i * 2].vy;
            p.x1 = sxy[i * 2 + 2].vx;
            p.y1 = sxy[i * 2 + 2].vy;
            p.x2 = sxy[i * 2 + 1].vx;
            p.y2 = sxy[i * 2 + 1].vy;
            p.x3 = sxy[i * 2 + 3].vx;
            p.y3 = sxy[i * 2 + 3].vy;
            a = i;
            if (i >= 4) {
                a = 7 - i;
            }
            t = br * a / 3;
            col = 0x3E000000 | (t << 16) | (t << 8) | t;
            *(u32 *)&p.r2 = *(u32 *)&p.r0 = col;
            a = i + 1;
            if (a >= 4) {
                a = 7 - a;
            }
            t = br * a / 3;
            col = 0x3E000000 | (t << 16) | (t << 8) | t;
            *(u32 *)&p.r1 = col;
            *(u32 *)&p.r3 = col;
            sz = z[i >> 1] >> 6;
            if ((u32)sz < 0x400) {
                SMOOTH_POLY(k * 7 + i, 0);
                GsSortPoly(&p, &gOt1[gActiveBuffer], sz);
            }
        }
    }
#ifndef VERSION_JP
    /* JP does not test the pause. */
    if (gFxPaused == 0)
#endif
    {
        gCriticalArcsFrame[arg0]++;
    }
    if (gCriticalArcsFrame[arg0] >= 25) {
        gFxOn[27][arg0] = 0;
    }
}

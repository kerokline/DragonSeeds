#include "vs.h"
#include "gte.h"
#include "smooth.h"

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void GsSortPoly(void *arg0, void *arg1, u16 arg2);
void GsSetLsMatrix(MATRIX *arg0);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 rand(void);

/* US 0x800B6B44 */
void Fx_DrawAuraMotes(s16 arg0) {
    DVECTOR sxy;
    MATRIX tmp;
    MATRIX m;
    SVECTOR v;
    s32 sz;
    POLY_FT4 *p;
    GsDOBJ2 *obj;
    PrimUv *src;
    s32 a;
    s32 n;
    PrimUv *tbl;
    s16 i;
    s16 j;
    s16 ang;
    u16 w;
    s16 b;
    u32 c;
    u32 t;
    s32 r;

    D_800C78F4[arg0] = (D_800C78F4[arg0] + 1) & 0xFFF;
    obj = gFighterModels[arg0];
    tmp = gIdentityMatrix;
    obj->coord2->coord = tmp;
    obj->coord2->flg = 0;
    GsGetLw(obj->coord2, &m);
    GsGetLs(obj->coord2, &m);
    GsSetLsMatrix(&m);
    p = &gAuraPrims[arg0];
    p->tag = 0x09000000;
    p->code = 0x2E;
    w = gFxAuraType[arg0] - 1;
    if (w >= 3) {
        w = 0;
    }
    n = gAuraUvIndices[(s16)w];
    tbl = gShotGlowUvs;
    src = &tbl[n];
    *(u32 *)&p->u0 = src->unk0;
    *(u32 *)&p->u1 = src->unk4;
    *(u16 *)&p->u2 = src->unk8;
    *(u16 *)&p->u3 = src->unkA;
    for (i = 0; i < 16; i++) {
        if (gAuraMotes[arg0][i].unk4 >= 1000) {
            if (rand() & 0xF) {
                continue;
            }
            gAuraMotes[arg0][i].unk0 = rand();
            gAuraMotes[arg0][i].unk8 = (rand() % 48 + 24) << 8;
            gAuraMotes[arg0][i].unk4 = 0;
            gAuraMotes[arg0][i].unk2 = gModelGroundPos[arg0].vx + (rand() & 0x3FF) - 0x200;
            gAuraMotes[arg0][i].unk6 = gModelGroundPos[arg0].vz + (rand() & 0x3FF) - 0x200;
            gAuraMotes[arg0][i].unkA = rand() % 4 + 1;
        }
        a = gAuraMotes[arg0][i].unk0;
        ang = gAuraMotes[arg0][i].unk0;
        v.vx = gAuraMotes[arg0][i].unk2 + rsin(a << 6) / 32;
        v.vy = gAuraMotes[arg0][i].unk4;
        v.vz = gAuraMotes[arg0][i].unk6 + rcos(a << 5) / 32;
        b = gAuraMotes[arg0][i].unk4;
        if (b < 0x80) {
            c = b * 2;
        } else if (b < 0x259) {
            c = 0xFF;
        } else {
            c = (1000 - b) * 255 / 400;
        }
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stsz(&sz);
        w = gAuraMotes[arg0][i].unkA;
        p->x0 = sxy.vx;
        p->y0 = sxy.vy;
        p->x1 = sxy.vx + w;
        p->y1 = sxy.vy;
        p->x2 = sxy.vx;
        p->y2 = sxy.vy + w;
        p->x3 = sxy.vx + w;
        p->y3 = sxy.vy + w;
        *(u32 *)&p->r0 = 0x2E000000 | (c << 16) | (c << 8) | c;
        sz >>= 6;
        if ((u32)sz < 0x400) {
            SMOOTH_POLY(i * 5, gAuraMotes[arg0][i].unk4);
            GsSortPoly(p, &gOt1[gActiveBuffer], sz);
        }
        for (j = 0; j < 4; j++) {
            r = rsin((ang << 6) - j * 8);
            v.vx = gAuraMotes[arg0][i].unk2 + r / 32;
            v.vy = gAuraMotes[arg0][i].unk4 - (j + 1) * 20;
            v.vz = gAuraMotes[arg0][i].unk6 + rcos((ang << 5) - j * 8) / 32;
            gte_ldv0(&v);
            gte_rtps();
            gte_stsxy(&sxy);
            gte_stsz(&sz);
            w = gAuraMotes[arg0][i].unkA;
            p->x0 = sxy.vx;
            p->y0 = sxy.vy;
            p->x1 = sxy.vx + w;
            p->y1 = sxy.vy;
            p->x2 = sxy.vx;
            p->y2 = sxy.vy + w;
            p->x3 = sxy.vx + w;
            p->y3 = sxy.vy + w;
            t = c >> (j + 1);
            *(u32 *)&p->r0 = 0x2E000000 | (t << 16) | (t << 8) | t;
            sz >>= 6;
            if ((u32)sz < 0x400) {
                SMOOTH_POLY(i * 5 + j + 1, gAuraMotes[arg0][i].unk4);
                GsSortPoly(p, &gOt1[gActiveBuffer], sz);
            }
        }
#ifdef VERSION_JP
        if ((*(u16 *)&gBattlePhase & 0xF) != 7) {
#else
        if ((gBattlePhase & 0xF) != 7 && gFxPaused == 0) {
#endif
            gAuraMotes[arg0][i].unk8 += 0x180;
            gAuraMotes[arg0][i].unk4 += gAuraMotes[arg0][i].unk8 >> 8;
            gAuraMotes[arg0][i].unk0++;
        }
    }
}

#include "vs.h"

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
u16 GetClut(s32 x, s32 y);
void Fx_MakeRingLevel(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

/* US 0x800AFE8C */
void Fx_InitDefeatDome(s32 arg0) {
    POLY_FT3 *p3;
    POLY_FT4 *p4;
    s16 i;
    s16 j;
    s16 k;
    s16 idx;
    s16 r;
    s32 s;
    s32 c;
    s32 m;
    s32 n;
    s16 a;
    u8 *b;

    b = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        idx = i + arg0 * 2;
        gDefeatDomeTris[idx] = (POLY_FT3 *)(b + i * 0x100);
        gDefeatDomeQuads[idx] = (POLY_FT4 *)(b + (i * 0x500 + 0x200));
    }
    gFxPrimAlloc += 0xC00;
    a = 3000;
    Fx_MakeRingLevel(gDefeatRingVerts, 4000, a, 1200, 8);
    gDefeatDomeVerts[0].vz = 0;
    gDefeatDomeVerts[0].vx = 0;
    gDefeatDomeVerts[0].vy = a;
    for (i = 0; i < 8; i++) {
        gDefeatDomeVerts[i * 4 + 1].vy = a * rcos(0x100) / 4096;
        r = a * rsin(0x100) / 4096;
        s = rsin(i << 9);
        c = rcos(i << 9);
        gDefeatDomeVerts[i * 4 + 1].vx = r * s / 4096;
        gDefeatDomeVerts[i * 4 + 1].vz = r * c / 4096;
        gDefeatDomeVerts[i * 4 + 2].vy = a * rcos(0x200) / 4096;
        r = a * rsin(0x200) / 4096;
        gDefeatDomeVerts[i * 4 + 2].vx = r * s / 4096;
        gDefeatDomeVerts[i * 4 + 2].vz = r * c / 4096;
        gDefeatDomeVerts[i * 4 + 3].vy = a * rcos(0x300) / 4096;
        r = a * rsin(0x300) / 4096;
        gDefeatDomeVerts[i * 4 + 3].vx = r * s / 4096;
        gDefeatDomeVerts[i * 4 + 3].vz = r * c / 4096;
        gDefeatDomeVerts[i * 4 + 4].vy = 0;
        gDefeatDomeVerts[i * 4 + 4].vx = a * s / 4096;
        gDefeatDomeVerts[i * 4 + 4].vz = a * c / 4096;
    }
    for (i = 0; i < 2; i++) {
        idx = i + arg0 * 2;
        a = 31;
        for (j = 0; j < 8; j++) {
            p3 = &gDefeatDomeTris[idx][j];
            p3->tag = 0x07000000;
            p3->clut = GetClut(0x1C0, 0xFC);
            p3->code = 0x26;
            p3->tpage = 0x28;
            p3->u0 = 0x20;
            p3->v0 = 0xA0;
            s = rsin(j << 9);
            c = rcos(j << 9);
            p3->u1 = a + c / 512;
            p3->v1 = a + s / 512 - 0x80;
            s = rsin((j + 1) << 9);
            c = rcos((j + 1) << 9);
            p3->u2 = a + c / 512;
            p3->v2 = a + s / 512 - 0x80;
        }
        for (k = 0; k < 8; k++) {
            for (j = 0; j < 3; j++) {
                p4 = &gDefeatDomeQuads[idx][k * 3 + j];
                p4->tag = 0x09000000;
                p4->clut = GetClut(0x1C0, 0xFC);
                p4->code = 0x2E;
                p4->tpage = 0x28;
                s = rsin(k << 9);
                c = rcos(k << 9);
                m = a * (j + 1);
                p4->u0 = m * c / 16384 + 0x20;
                p4->v0 = m * s / 16384 - 0x60;
                n = a * (j + 2);
                p4->u2 = n * c / 16384 + 0x20;
                p4->v2 = n * s / 16384 - 0x60;
                s = rsin((k + 1) << 9);
                c = rcos((k + 1) << 9);
                p4->u1 = m * c / 16384 + 0x20;
                p4->v1 = m * s / 16384 - 0x60;
                p4->u3 = n * c / 16384 + 0x20;
                p4->v3 = n * s / 16384 - 0x60;
            }
        }
        for (j = 24; j < 32; j++) {
            p4 = &gDefeatDomeQuads[idx][j];
            p4->tag = 0x09000000;
            p4->clut = 0x3F9D;
            p4->code = 0x2E;
            p4->tpage = 0x2B;
            *(u16 *)&p4->u0 = 0x4044;
            *(u16 *)&p4->u1 = 0x407C;
            *(u16 *)&p4->u2 = 0x7F44;
            *(u16 *)&p4->u3 = 0x7F7C;
        }
    }
}

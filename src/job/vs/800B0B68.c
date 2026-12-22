#include "common.h"

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

/* A PsyQ POLY_GT3 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} POLY_GT3;

/* A PsyQ POLY_GT4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

typedef struct {
    u16 v0, v1, v2;
} TriIdx;

typedef struct {
    u16 v0, v1, v2, v3;
} QuadIdx;

/* US 0x800B0B68 */
void Fx_LoadMeshShaded(u16 *p, s16 *nvert, SVECTOR *vert, s16 *ntri, TriIdx *tri,
                   POLY_GT3 *gt3, s16 *nquad, QuadIdx *quad, POLY_GT4 *gt4) {
    s32 i;

    *nvert = *p++;
    for (i = 0; i < *nvert; i++) {
        vert[i].vx = *p++;
        vert[i].vy = *p++;
        vert[i].vz = *p++;
    }
    if (ntri == 0) {
        p++;
    } else {
        *ntri = *p++;
        for (i = 0; i < *ntri; i++) {
            tri[i].v0 = p[0];
            tri[i].v1 = p[1];
            tri[i].v2 = p[2];
            gt3[i].tag = 0x09000000;
            gt3[i].clut = p[4];
            gt3[i].code = 0x36;
            gt3[i].tpage = p[3] | 0x20;
            gt3[i].u0 = p[5];
            gt3[i].v0 = p[6];
            gt3[i].u1 = p[7];
            gt3[i].v1 = p[8];
            gt3[i].u2 = p[9];
            gt3[i].v2 = p[10];
            gt3[i].r0 = p[11];
            gt3[i].g0 = p[12];
            gt3[i].b0 = p[13];
            gt3[i].r1 = p[14];
            gt3[i].g1 = p[15];
            gt3[i].b1 = p[16];
            gt3[i].r2 = p[17];
            gt3[i].g2 = p[18];
            gt3[i].b2 = p[19];
            p += 20;
                }
    }
    if (nquad != 0) {
        p++;
        *nquad = *p++;
        for (i = 0; i < *nquad; i++) {
            quad[i].v0 = p[0];
            quad[i].v1 = p[1];
            quad[i].v2 = p[2];
            quad[i].v3 = p[3];
            gt4[i].tag = 0x0C000000;
            gt4[i].clut = p[5];
            gt4[i].code = 0x3E;
            gt4[i].tpage = p[4] | 0x20;
            gt4[i].u0 = p[6];
            gt4[i].v0 = p[7];
            gt4[i].u1 = p[8];
            gt4[i].v1 = p[9];
            gt4[i].u2 = p[10];
            gt4[i].v2 = p[11];
            gt4[i].u3 = p[12];
            gt4[i].v3 = p[13];
            gt4[i].r0 = p[14];
            gt4[i].g0 = p[15];
            gt4[i].b0 = p[16];
            gt4[i].r1 = p[17];
            gt4[i].g1 = p[18];
            gt4[i].b1 = p[19];
            gt4[i].r2 = p[20];
            gt4[i].g2 = p[21];
            gt4[i].b2 = p[22];
            gt4[i].r3 = p[23];
            gt4[i].g3 = p[24];
            gt4[i].b3 = p[25];
            p += 26;
                }
    }
}

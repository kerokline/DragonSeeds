#include "vs.h"

typedef struct {
    s16 v0;
    s16 v1;
    s16 v2;
} Tri;

typedef struct {
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
} Quad;

/* US 0x800B0E98 */
void Fx_LoadMeshFlat(u16 *src, s16 *nverts, SVECTOR *verts, s16 *ntri, Tri *tri, POLY_FT3 *ft3,
                   s16 *nquad, Quad *quad, POLY_FT4 *ft4) {
    s32 i;

    *nverts = *src++;
    for (i = 0; i < *nverts; i++) {
        verts[i].vx = *src++;
        verts[i].vy = *src++;
        verts[i].vz = *src++;
    }
    if (ntri == 0) {
        src++;
    } else {
        *ntri = *src++;
        for (i = 0; i < *ntri; i++) {
            tri[i].v0 = src[0];
            tri[i].v1 = src[1];
            tri[i].v2 = src[2];
            ft3[i].tag = 0x07000000;
            ft3[i].clut = src[4];
            ft3[i].code = 0x26;
            ft3[i].tpage = src[3] | 0x20;
            ft3[i].u0 = src[5];
            ft3[i].v0 = src[6];
            ft3[i].u1 = src[7];
            ft3[i].v1 = src[8];
            ft3[i].u2 = src[9];
            ft3[i].v2 = src[10];
            ft3[i].r0 = src[11];
            ft3[i].g0 = src[12];
            ft3[i].b0 = src[13];
            src += 20;
        }
    }
    src++;
    if (nquad != 0) {
        *nquad = *src++;
        for (i = 0; i < *nquad; i++) {
            quad[i].v0 = src[0];
            quad[i].v1 = src[1];
            quad[i].v2 = src[2];
            quad[i].v3 = src[3];
            ft4[i].tag = 0x09000000;
            ft4[i].clut = src[5];
            ft4[i].code = 0x2E;
            ft4[i].tpage = src[4] | 0x20;
            ft4[i].u0 = src[6];
            ft4[i].v0 = src[7];
            ft4[i].u1 = src[8];
            ft4[i].v1 = src[9];
            ft4[i].u2 = src[10];
            ft4[i].v2 = src[11];
            ft4[i].u3 = src[12];
            ft4[i].v3 = src[13];
            ft4[i].r0 = src[14];
            ft4[i].g0 = src[15];
            ft4[i].b0 = src[16];
            src += 26;
        }
    }
}

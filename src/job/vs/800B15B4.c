#include "common.h"
#include "gte.h"

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

/* A PsyQ POLY_GT3 (libgpu.h layout), with the colors as words. */
typedef struct {
    P_TAG tag;
    u32 rgb0;
    s32 xy0;
    s32 uv0;
    u32 rgb1;
    s32 xy1;
    s32 uv1;
    u32 rgb2;
    s32 xy2;
    s32 uv2;
} POLY_GT3;

/* A PsyQ POLY_GT4 (libgpu.h layout), with the colors as words. */
typedef struct {
    P_TAG tag;
    u32 rgb0;
    s32 xy0;
    s32 uv0;
    u32 rgb1;
    s32 xy1;
    s32 uv1;
    u32 rgb2;
    s32 xy2;
    s32 uv2;
    u32 rgb3;
    s32 xy3;
    s32 uv3;
} POLY_GT4;

typedef struct {
    s32 unk0;
    P_TAG *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

extern Struct_8005AC80 D_8005AC80[];
extern s16 D_800972FC[];

/* US 0x800B15B4 */
void func_800B15B4(s16 n, SVECTOR *verts, s16 ntri, s16 (*tri)[3], POLY_GT3 *tp, s16 nquad,
                   s16 (*quad)[4], POLY_GT4 *qp, u8 r, u8 g, u8 b, s32 h, s32 h2) {
    SVECTOR off;
    SVECTOR v0;
    SVECTOR buf[3];
    s32 i;
    s32 j;
    s32 z;
    u32 c;
    u32 black;
    Struct_8005AC80 *ot;
    Struct_8005AC80 *ot2;
    POLY_GT3 *p;
    POLY_GT4 *q;
    s16 (*t)[3];
    s16 (*u)[4];
    s32 *SZ;
    s32 *SXY;

    SZ = (s32 *)0x1F800184;
    SXY = (s32 *)0x1F800000;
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
        p->xy0 = SXY[(*t)[0]];
        p->xy1 = SXY[(*t)[1]];
        p->xy2 = SXY[(*t)[2]];
        z = (SZ[(*t)[0]] + SZ[(*t)[1]] + SZ[(*t)[2]]) / 3;
        z >>= 6;
        p->rgb0 = p->rgb1 = p->rgb2 = c;
        if ((u32)z < 0x400) {
            ot = &D_8005AC80[D_800972FC[0]];
            p->tag.addr = ot->unk4[z].addr;
            ot->unk4[z].addr = (u32)p;
        }
    }
    c &= 0xFFFFFF;
    c |= 0x3E000000;
    black = 0x3E000000;
    for (i = 0; i < nquad; i++) {
        q = &qp[i];
        u = &quad[i];
        q->xy0 = SXY[(*u)[0]];
        q->xy1 = SXY[(*u)[1]];
        q->xy2 = SXY[(*u)[2]];
        q->xy3 = SXY[(*u)[3]];
        z = (SZ[(*u)[0]] + SZ[(*u)[1]] + SZ[(*u)[2]] + SZ[(*u)[3]]) / 4;
        if (i % 5 == 4) {
            q->rgb0 = q->rgb1 = black;
            q->rgb2 = q->rgb3 = c;
        } else {
            q->rgb0 = q->rgb1 = q->rgb2 = q->rgb3 = c;
        }
        z >>= 6;
        if ((u32)z < 0x400) {
            ot2 = &D_8005AC80[D_800972FC[0]];
            q->tag.addr = ot2->unk4[z].addr;
            ot2->unk4[z].addr = (u32)q;
        }
    }
}

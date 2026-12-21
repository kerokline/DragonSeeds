// 93 differences (US func_800B4364, 2552 retail vs 2551 ours). First difference: row 485, the branch over block A goes one instruction short (0x800B4EE0, retail 0x800B4EE4); then rows 513-514, retail sign-extends the state with sll 16/sra 9 where ours uses sll 7.
#include "common.h"
#include "gte.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;

typedef struct {
    u32 unk0;
    GsCOORDINATE2 *coord2;
    u8 pad[0x138];
} Struct_800EEE50;

typedef struct {
    s32 unk0;
    u32 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

/* A PsyQ POLY_FT4 (libgpu.h layout), uv as halfwords. */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} FT4;

typedef struct {
    s16 x, y, z, pad;
} Vec4S;

/* 0x20 bytes: a mesh for func_800B1114. */
typedef struct {
    s16 *pn;
    SVECTOR *v;
    s16 *pt;
    void *tri;
    void **tp;
    s16 *pq;
    void *quad;
    void **qp;
} Mesh;

/* 14 bytes: a ring part (effects 2 and 5 and the others). */
typedef struct {
    u8 b0, b1, b2, b3;
    s16 e4;
    u16 e6;
    s16 e8;
    s16 eA;
    s16 eC;
} Rec14;

/* 10 bytes. */
typedef struct {
    u8 b0, b1, b2, b3;
    s16 e4;
    s8 b6;
    s8 b7;
    u8 b8;
    s8 b9;
} Rec10;

#define gte_stsxy3_ft4(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 16(%0)\n\t"                                   \
                     "swc2 $14, 24(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

void func_800345A0(MATRIX *arg0);
void func_800345D0(VECTOR *arg0);
void func_80034B10(SVECTOR *v, VECTOR *out, s32 *flag);
void func_80034B40(SVECTOR *arg0, MATRIX *arg1);
void func_80034460(MATRIX *arg0, VECTOR *arg1);
s32 func_80035060(s32 arg0, s32 arg1);
void func_800349D8(s32 *arg0, s32 *arg1);
s32 func_80034350(s32 arg0);
s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_8003682C(MATRIX *arg0);
void func_800B06F4(SVECTOR *arg0, void *arg1, s32 arg2);
void func_800B0918(SVECTOR *arg0, void *arg1, s32 arg2);
void func_800B1114(s16 n, SVECTOR *v, s16 ntri, void *tri, void *tp, s16 nquad, void *quad,
                   void *qp, u8 r, u8 g, u8 b);
void func_800B15B4(s16 n, SVECTOR *verts, s16 ntri, void *tri, void *tp, s16 nquad, void *quad,
                   void *qp, u8 r, u8 g, u8 b, s32 h, s32 h2);

extern s16 D_800972FC;
extern Struct_8005AC80 D_8005AC80[];
extern s16 D_800C7110[];
extern s16 D_800ED67C[];
extern s16 D_800ED660[];
extern s16 D_800ED678[];
extern s16 D_800EDB00[];
extern s16 D_800EC6F4[];
extern s16 D_800ECA40[];
extern s16 D_800ED6A0[][2];
extern s16 D_800EB878[][2];
extern Vec4S D_800EDB08[];
extern Vec4S D_8008BB00[];
extern Vec4S D_8008BAC8[];
extern Vec4S D_8008C8A0[];
extern s32 D_8008D618;
extern u16 D_800C483C[];
extern u16 D_800C4A6C[];
extern u16 D_800C4A78[];
extern SVECTOR D_800ED028;
extern Struct_800EEE50 D_800EEE50[];
extern VECTOR D_800C4750;
extern Mesh D_800C7564[];
extern s32 D_800C711C[];
extern SVECTOR D_800C7108;
extern FT4 *D_800C9910[];
extern s16 D_800C9D20;
extern SVECTOR D_800C9D30[];
extern s16 D_800CA038;
extern s16 D_800CA040[][3];
extern void *D_800CA0A0[];
extern s16 D_800CA0B0;
extern s16 D_800CA0C0[][4];
extern void *D_800CA340[];
extern s16 D_800CB3D0;
extern SVECTOR D_800CB3E0[];
extern s16 D_800CB5E8;
extern s16 D_800CB5F0[][3];
extern void *D_800CB650[];
extern s16 D_800CB660;
extern s16 D_800CB670[][4];
extern void *D_800CB7F0[];
extern s16 D_800C7624[];
extern SVECTOR D_800CA690[];
extern void *D_800CA380[];
extern SVECTOR D_800CA390[];
extern void *D_800CA350[];
extern SVECTOR D_800CA490[];
extern void *D_800CA360[];
extern SVECTOR D_800CA590[];
extern void *D_800CA370[];
extern SVECTOR D_800CAB10[];
extern SVECTOR D_800CAC10[];
extern s16 D_800C7134[];
extern Rec14 D_800C7148[];
extern Rec14 D_800C72C4[];
extern Rec14 D_800C73A4[];
extern FT4 *D_800CB800[];
extern u16 D_800C4790[][4];
extern u16 D_800C47B8[][4];
extern u16 D_800C47F8[][4];
extern Rec10 *D_800C9320;
extern Rec10 *D_800C78D4[];
extern u8 D_800C78E0[];
extern u8 D_800C78E4[];
extern u8 D_800C78E8[];
extern FT4 *D_800CB810[];
extern u8 D_800C7100[][2];
extern s32 D_800C4A84[][3];
extern SVECTOR D_800C9800[];
extern u8 *D_800C9900[];
extern s32 D_800EDAD0;
extern s16 D_800C70F4[];

/* US 0x800B4364 */
void func_800B4364(s32 i, s32 k, s32 n) {
    s16 xy[2];
    SVECTOR q[4];
    SVECTOR sv;
    s32 vec[3];
    s32 sq[3];
    VECTOR scale;
    VECTOR tr0;
    VECTOR trA;
    VECTOR trB;
    VECTOR trC;
    MATRIX mD8;
    MATRIX mF8;
    MATRIX m118;
    MATRIX lw;
    s32 flag;
    s32 z;
    s32 sz0;
    s32 sz1;
    s16 idx;
    s16 sc170;
    s16 cnt;
    s16 dist;
    s32 ang;
    s16 o;
    s32 r;
    s16 len;
    u16 stt;
    u16 s2;
    s32 u;
    s32 w;
    u16 s3;
    u16 s4;
    s16 hh;
    s16 j;
    s32 fp;
    s16 t3;
    s32 d1, d2, d3, dz, t1, t2, c1, c2, c3, c4, c5;
    s16 ix;
    s32 sc;
    s32 sx;
    s16 dur;
    s32 stv;
    u16 tval;
    u16 st;
    s32 az;
    Struct_800EEE50 *obj;
    Vec4S *pos;
    Mesh *e;
    FT4 *p;
    Rec14 *tab;
    Rec14 *rc;
    Rec10 *rd;

    idx = D_800972FC + i * 2;
    o = i ^ 1;
    r = D_800C7110[n];
    if (D_800ED67C[i] == 0) {
        D_800ED660[i] = 0;
        D_800ED678[i] = 0;
        D_800EDB00[i] = 0;
        D_800EC6F4[i] = 0;
        D_800ECA40[i] = (D_800ED6A0[k][i] == 1) ? 13 : 10;
        D_800EDB08[i].x = D_8008BB00[i].x;
        D_800EDB08[i].y = D_8008BB00[i].y;
        D_800EDB08[i].z = D_8008BB00[i].z;
    } else if (D_800ED67C[i] == 26) {
        D_800EDB08[i].x = -D_8008BAC8[o].x;
        D_800EDB08[i].y = D_8008BAC8[o].y;
        D_800EDB08[i].z = D_8008BAC8[o].z;
    }
    tval = D_800C483C[D_8008D618];
    if (D_800ED6A0[k][i] == 1) {
        vec[0] = -D_8008C8A0[o].x - D_800EDB08[i].x;
        obj = &D_800EEE50[i];
        vec[1] = D_8008C8A0[o].y - D_800EDB08[i].y;
        dz = (s16)tval - D_8008C8A0[o].z - D_800EDB08[i].z;
    } else if (D_800EDB00[i] == 0) {
        vec[0] = D_8008BAC8[o].x - D_800EDB08[i].x;
        obj = &D_800EEE50[i];
        vec[1] = D_8008BAC8[o].y - D_800EDB08[i].y;
        dz = (s16)tval - D_8008BAC8[o].z - D_800EDB08[i].z;
    } else {
        vec[0] = -D_8008C8A0[i].x - D_800EDB08[i].x;
        obj = &D_800EEE50[o];
        vec[1] = D_8008C8A0[i].y - D_800EDB08[i].y;
        dz = (s16)tval - D_800EDB08[i].z - D_8008C8A0[i].z;
    }
    if (dz < 0) {
        vec[2] = -dz;
    } else {
        vec[2] = dz;
    }
    sc170 = 0x1000;
    ang = func_80035060(vec[0], vec[2]);
    fp = -func_80035060(vec[1], vec[2]);
    func_800349D8(vec, sq);
    dist = func_80034350(sq[0] + sq[1] + sq[2]);
    D_800ED028.vz = 0;
    D_800ED028.vy = ang;
    D_800ED028.vx = fp;
    func_80034B40(&D_800ED028, &mD8);
    az = D_800ED67C[i] << 7;
    D_800ED028.vy = ang;
    D_800ED028.vx = fp;
    D_800ED028.vz = az;
    func_80034B40(&D_800ED028, &mF8);
    s3 = D_800C4A6C[n];
    s4 = D_800C4A78[n];
    if (D_800ED6A0[k][i] == 2) {
        stv = D_800ED67C[i];
        st = D_800ED67C[i];
        if (stv >= 10) {
            if (stv < 26) {
                sc170 = (26 - stv) << 8;
                s2 = 10;
                s4 = ((s16)s4 * (26 - stv)) / 16;
            } else if (stv >= 37) {
                s4 = ((s16)s4 * (43 - stv)) / 10;
                s3 = ((s16)s3 * (43 - stv)) / 10;
                s2 = 10;
            } else {
                s2 = st - 26;
            }
        } else {
            s2 = st;
        }
    } else if (D_800ED6A0[k][i] == 4) {
        stv = D_800ED67C[i];
        st = D_800ED67C[i];
        if (stv >= 10) {
            s4 = ((s16)s4 * (16 - stv)) / 6;
            s3 = ((s16)s3 * (16 - stv)) / 6;
            s2 = 10;
        } else {
            s2 = st;
        }
    } else {
        stv = D_800ED67C[i];
        st = D_800ED67C[i];
        if (stv >= 13) {
            s4 = ((s16)s4 * (19 - stv)) / 6;
            s3 = ((s16)s3 * (19 - stv)) / 6;
            s2 = 13;
        } else {
            s2 = st;
        }
    }
    if (D_800ED6A0[k][i] == 4) {
        len = ((dist - r - r * sc170 / 4096) * (s16)s2) / D_800ECA40[i] + r;
    } else if (D_800ED6A0[k][i] == 2 && D_800EDB00[i] == 0) {
        len = ((dist - r - r * sc170 / 4096) * (s16)s2) / D_800ECA40[i] + r;
    } else {
        len = ((dist - r) * (s16)s2) / D_800ECA40[i] + r;
    }

    /* The main part: n < 6. */
    if (n < 6) {
        sx = (u16)D_800ED67C[i];
        func_800345A0(&mF8);
        func_800345D0(&D_800C4750);
        sv.vx = sv.vy = 0;
        sv.vz = len;
        func_80034B10(&sv, &tr0, &flag);
        D_800ED028.vy = ang + 0x800;
        D_800ED028.vx = -fp;
        az = (s16)sx << 7;
        D_800ED028.vz = az;
        func_80034B40(&D_800ED028, &m118);
        m118.t[0] = D_800EDB08[i].x + tr0.vx;
        m118.t[1] = D_800EDB08[i].y + tr0.vy;
        m118.t[2] = D_800EDB08[i].z + tr0.vz;
        scale.vx = scale.vy = D_800C711C[n];
        sx = sc170;
        scale.vz = D_800C711C[n] * sx / 4096;
        func_80034460(&m118, &scale);
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        e = &D_800C7564[n];
        func_800B1114(*e->pn, e->v, *e->pt, e->tri, e->tp[idx], *e->pq, e->quad, e->qp[idx], s3,
                      s3, s3);
        if (n < 3) {
            gte_ldv0(&D_800C7108);
            gte_rtps();
            gte_stsxy(xy);
            gte_stsz(&z);
            d1 = (sx * 50000 / 4096) / (z / 4 + 500);
            p = D_800C9910[idx];
            p->x0 = xy[0] - d1;
            p->y0 = xy[1] - d1;
            p->x1 = xy[0] + d1;
            p->y1 = xy[1] - d1;
            p->x2 = xy[0] - d1;
            p->y2 = xy[1] + d1;
            p->x3 = xy[0] + d1;
            p->y3 = xy[1] + d1;
            c1 = (s16)s3;
            if (n != 0) {
                c1 <<= 1;
            }
            p->r0 = p->g0 = p->b0 = c1;
            z = z >> 6;
            if ((u32)z < 0x400) {
                p->tag = (p->tag & 0xFF000000) | (D_8005AC80[D_800972FC].unk4[z] & 0xFFFFFF);
                D_8005AC80[D_800972FC].unk4[z] =
                    (D_8005AC80[D_800972FC].unk4[z] & 0xFF000000) | ((u32)p & 0xFFFFFF);
            }
        }
    }
    if (n < 3) {
        az = D_800ED67C[i] << 7;
        D_800ED028.vy = ang + 0x800;
        D_800ED028.vx = -fp;
        D_800ED028.vz = az;
        func_80034B40(&D_800ED028, &m118);
        m118.t[0] = D_800EDB08[i].x;
        m118.t[1] = D_800EDB08[i].y;
        m118.t[2] = D_800EDB08[i].z;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        if (D_800ED6A0[k][i] == 2 && D_800EDB00[i] == 0) {
            hh = ((dist - r * 2) * (s16)s2) / D_800ECA40[i] - 600;
        } else {
            hh = len - r - 600;
        }
        func_800B15B4(D_800C9D20, D_800C9D30, D_800CA038, D_800CA040, D_800CA0A0[idx], D_800CA0B0,
                      D_800CA0C0, D_800CA340[idx], s4, s4, s4, hh, 0);
    }
    if (n == 5) {
        m118 = mF8;
        func_800345A0(&m118);
        func_800345D0(&D_800C4750);
        if (D_800ED6A0[k][i] == 2 && D_800EDB00[i] == 0) {
            sv.vz = ((dist - r * 2) * (s16)s2) / D_800ECA40[i] + r;
        } else {
            sv.vz = len;
        }
        sv.vx = sv.vy = 0;
        func_80034B10(&sv, &tr0, &flag);
        m118.t[0] = D_800EDB08[i].x + tr0.vx;
        m118.t[1] = D_800EDB08[i].y + tr0.vy;
        m118.t[2] = D_800EDB08[i].z + tr0.vz;
        scale.vx = scale.vy = scale.vz = 0x2000;
        func_80034460(&m118, &scale);
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        func_800B1114(D_800CB3D0, D_800CB3E0, D_800CB5E8, D_800CB5F0, D_800CB650[idx], D_800CB660,
                      D_800CB670, D_800CB7F0[idx], s4, s4, s4);
    }
    if (n >= 3 && n < 6) {
        m118 = mF8;
        scale.vx = scale.vy = 0x1000;
        scale.vz = (s16)len - D_800C7624[n - 3] * sc170 / 4096;
        func_80034460(&m118, &scale);
        m118.t[0] = D_800EDB08[i].x;
        m118.t[1] = D_800EDB08[i].y;
        m118.t[2] = D_800EDB08[i].z;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        c2 = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
        func_800B06F4(D_800CA690, D_800CA380[idx], c2);
    }
    if (n >= 3 && n < 5) {
        func_800345A0(&mD8);
        func_800345D0(&D_800C4750);
        sv.vx = sv.vy = 0;
        sv.vz = len;
        func_80034B10(&sv, &trA, &flag);
        if (n == 3) {
            sv.vx = sv.vy = 0;
            sv.vz = len - 0x5C;
            func_80034B10(&sv, &trB, &flag);
            sv.vx = sv.vy = 0;
            sv.vz = len - 0xAC;
            func_80034B10(&sv, &trC, &flag);
        }
        m118 = mF8;
        pos = &D_800EDB08[i];
        m118.t[0] = pos->x + trA.vx;
        m118.t[1] = pos->y + trA.vy;
        m118.t[2] = pos->z + trA.vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        if (n == 3) {
            c3 = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
            func_800B0918(D_800CA390, D_800CA350[idx], c3);
            m118.t[0] = pos->x + trB.vx;
            m118.t[1] = pos->y + trB.vy;
            m118.t[2] = pos->z + trB.vz;
            obj->coord2->coord = m118;
            obj->coord2->flg = 0;
            func_800385E0(obj->coord2, &lw);
            func_800388A0(obj->coord2, &lw);
            func_8003682C(&lw);
            func_800B06F4(D_800CA490, D_800CA360[idx], c3);
            m118.t[0] = pos->x + trC.vx;
            m118.t[1] = pos->y + trC.vy;
            m118.t[2] = pos->z + trC.vz;
            obj->coord2->coord = m118;
            obj->coord2->flg = 0;
            func_800385E0(obj->coord2, &lw);
            func_800388A0(obj->coord2, &lw);
            func_8003682C(&lw);
            func_800B06F4(D_800CA590, D_800CA370[idx], c3);
        } else {
            c3 = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
            func_800B06F4(D_800CAB10, D_800CA350[idx], c3);
            func_800B06F4(D_800CAC10, D_800CA360[idx], c3);
        }
    }

    /* Ring parts (loop 1). */
    cnt = D_800C7134[n];
    if (D_800C7134[n] != 0) {
        if (n == 2) {
            tab = D_800C7148;
        } else if (n == 5) {
            tab = D_800C72C4;
        } else {
            tab = D_800C73A4;
        }
        m118 = mD8;
        m118.t[0] = D_800EDB08[i].x;
        m118.t[1] = D_800EDB08[i].y;
        m118.t[2] = D_800EDB08[i].z;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        for (j = 0; j < cnt; j++) {
            u = D_800ED67C[i];
            if (D_800ED67C[i] >= 27) {
                u = D_800ED67C[i] - 26;
            }
            rc = &tab[j];
            t1 = (s16)(u - rc->b0 * D_800ECA40[i] / 13);
            if (t1 >= 0 && t1 < rc->b1) {
                s3 = ((rc->b1 - t1) << 7) / rc->b1;
                p = &D_800CB800[idx][j];
                q[0].vx = q[1].vx = (rc->e8 + rc->eC) * func_800341A0(rc->eA) / 4096;
                q[2].vx = q[3].vx = rc->e8 * func_800341A0(rc->eA) / 4096;
                q[0].vy = q[1].vy = (rc->e8 + rc->eC) * func_800340D0(rc->eA) / 4096;
                q[2].vy = q[3].vy = rc->e8 * func_800340D0(rc->eA) / 4096;
                q[0].vz = q[2].vz = (dist * rc->e4) / 4096 - rc->e6;
                q[1].vz = q[3].vz = (dist * rc->e4) / 4096;
                gte_ldv3c(q);
                gte_rtpt();
                gte_stsxy3_ft4(p);
                gte_avsz3();
                gte_stsz(&sz0);
                gte_ldv0(&q[3]);
                gte_rtps();
                gte_stsxy(&p->x3);
                gte_stsz(&sz1);
                ix = (t1 + rc->b3) % 5;
                p->uv0 = D_800C4790[ix][0];
                p->uv1 = D_800C4790[ix][1];
                p->uv2 = D_800C4790[ix][2];
                p->uv3 = D_800C4790[ix][3];
                c4 = (s16)s3;
                *(u32 *)&p->r0 = 0x2E000000 | (c4 << 16) | (c4 << 8) | c4;
                z = (sz0 * 3 + sz1) / 256;
                if ((u32)z < 0x400) {
                    p->tag = (p->tag & 0xFF000000) | (D_8005AC80[D_800972FC].unk4[z] & 0xFFFFFF);
                    D_8005AC80[D_800972FC].unk4[z] = (D_8005AC80[D_800972FC].unk4[z] & 0xFF000000) |
                                                     ((u32)p & 0xFFFFFF);
                }
            }
        }
    }

    /* Parts (loop 2). */
    if (n - 6 < 2U || (n == 8 && D_800ED67C[i] < 36)) {
        D_800C9320 = D_800C78D4[n - 6];
        u = D_800ED67C[i];
        cnt = D_800C78E0[n - 6];
        if (D_800ED67C[i] >= 27) {
            u = D_800ED67C[i] - 26;
        }
        m118 = mD8;
        m118.t[0] = D_800EDB08[i].x;
        m118.t[1] = D_800EDB08[i].y;
        m118.t[2] = D_800EDB08[i].z;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        for (j = 0; j < cnt; j++) {
            s16 a3;
            s16 t0;
            s32 a2;
            rd = &D_800C9320[j];
            sx = u - (rd->b0 * D_800ECA40[i]) / 128;
            if (D_800EDB00[i] != 0) {
                a3 = (s16)rd->b2 / 8;
                t0 = rd->b1 * 10 / 128;
            } else {
                a3 = D_800C78E8[D_800ED6A0[k][i] - 1] * rd->b2 / 128;
                t0 = D_800C78E4[D_800ED6A0[k][i] - 1] * rd->b1 / 128;
            }
            if ((s16)sx >= 0 && (s16)sx <= a3) {
                p = &D_800CB810[idx][j];
                sv.vx = D_800C9320[j].b6;
                if (D_800ED6A0[k][i] == 1 || D_800EDB00[i] == 1) {
                    sv.vz = (dist * D_800C9320[j].e4) / 4096;
                } else {
                    sv.vz = ((dist - D_800C9320[j].b8 * 2) * D_800C9320[j].e4) / 4096;
                }
                if ((s16)sx < t0) {
                    sv.vy = D_800C9320[j].b7;
                    sc = 0x1000;
                    p->r0 = p->g0 = p->b0 = 0x80;
                } else {
                    s32 q;
                    q = ((a3 - (s16)sx) << 7) / (a3 - t0);
                    sv.vy = D_800C9320[j].b7 + D_800C9320[j].b9 * ((s16)sx - t0);
                    sc = 0x1000 - (((s16)sx - t0) << 7);
                    p->r0 = p->g0 = p->b0 = q;
                }
                gte_ldv0(&sv);
                gte_rtps();
                gte_stsxy(xy);
                gte_stsz(&z);
                a2 = (D_800C9320[j].b8 * 500) / (z / 4 + 500);
                if (n == 6) {
                    d2 = ((s16)a2 * sc) / 4096;
                    p->x0 = xy[0] - (s16)d2 / 2;
                    p->x1 = xy[0] + (s16)d2 / 2;
                    p->y0 = xy[1] - d2;
                    p->y1 = xy[1] - d2;
                    p->x2 = xy[0] - d2;
                    p->y2 = xy[1] + d2;
                    p->x3 = xy[0] + d2;
                    p->y3 = xy[1] + d2;
                    ix = ((s16)sx + D_800C9320[j].b3) % 8;
                    p->clut = 0x3C1C;
                    p->tpage = 0x27;
                    p->uv0 = D_800C47F8[ix][0];
                    p->uv1 = D_800C47F8[ix][1];
                    p->uv2 = D_800C47F8[ix][2];
                    p->uv3 = D_800C47F8[ix][3];
                } else if (n == 7) {
                    p->x0 = xy[0] - a2;
                    p->x1 = xy[0] + a2;
                    p->y0 = xy[1] - a2;
                    p->y1 = xy[1] - a2;
                    p->x2 = xy[0] - a2;
                    p->y2 = xy[1] + a2;
                    p->x3 = xy[0] + a2;
                    p->y3 = xy[1] + a2;
                    ix = ((s16)sx + D_800C9320[j].b3) % 8;
                    p->uv0 = D_800C47B8[ix][2];
                    p->uv1 = D_800C47B8[ix][3];
                    p->uv2 = D_800C47B8[ix][0];
                    p->uv3 = D_800C47B8[ix][1];
                } else {
                    p->x0 = xy[0] - a2;
                    p->x1 = xy[0] + a2;
                    p->y0 = xy[1] - a2;
                    p->y1 = xy[1] - a2;
                    p->x2 = xy[0] - a2;
                    p->y2 = xy[1] + a2;
                    p->x3 = xy[0] + a2;
                    p->y3 = xy[1] + a2;
                    ix = ((s16)sx * 7 + D_800C9320[j].b3) % 5;
                    p->uv0 = D_800C4790[ix][1];
                    p->uv1 = D_800C4790[ix][3];
                    p->uv2 = D_800C4790[ix][0];
                    p->uv3 = D_800C4790[ix][2];
                }
                z = z >> 6;
                if (D_800ED6A0[k][i] == 1 || (D_800ED6A0[k][i] == 2 && D_800ED67C[i] >= 27)) {
                    if (z > 10) {
                        z -= 10;
                    }
                }
                if ((u32)z < 0x400) {
                    p->tag = (p->tag & 0xFF000000) | (D_8005AC80[D_800972FC].unk4[z] & 0xFFFFFF);
                    D_8005AC80[D_800972FC].unk4[z] = (D_8005AC80[D_800972FC].unk4[z] & 0xFF000000) |
                                                     ((u32)p & 0xFFFFFF);
                }
            }
        }
    }

    /* Rings (loop 3). */
    if (n < 6) {
        for (j = 0; j < 3; j++) {
            sx = (u16)D_800ED67C[i] - (D_800ED67C[i] < 26 ? D_800C7100[j][0] : (s16)(D_800C7100[j][0] + 26));
            t3 = D_800C7100[j][1];
            w = (s16)sx;
            if (w >= 0 && w < t3) {
                func_800345A0(&mD8);
                func_800345D0(&D_800C4750);
                sv.vx = sv.vy = 0;
                sv.vz = (dist * D_800C7100[j][0]) / D_800ECA40[i];
                func_80034B10(&sv, &tr0, &flag);
                d3 = (w * 3 * 2048) / t3;
                m118 = mD8;
                scale.vz = 0x1000;
                scale.vx = scale.vy = d3 + 0x1000;
                func_80034460(&m118, &scale);
                m118.t[0] = D_800EDB08[i].x + tr0.vx;
                m118.t[1] = D_800EDB08[i].y + tr0.vy;
                m118.t[2] = D_800EDB08[i].z + tr0.vz;
                obj->coord2->coord = m118;
                obj->coord2->flg = 0;
                func_800385E0(obj->coord2, &lw);
                func_800388A0(obj->coord2, &lw);
                func_8003682C(&lw);
                {
                    s32 w1 = D_800C4A84[n][1] * (t3 - w) / t3;
                    s32 w2 = D_800C4A84[n][2] * (t3 - w) / t3;
                    s32 w0 = D_800C4A84[n][0] * (t3 - w) / t3;
                    c5 = ((w1 << 8) | 0x2E000000);
                    c5 = (w2 << 16) | c5 | w0;
                }
                func_800B0918(D_800C9800, D_800C9900[idx] + j * 640, c5);
            }
        }
    }

    if (D_800EDAD0 == 0) {
        D_800ED67C[i]++;
    }
    if (D_800ED67C[i] >= D_800C70F4[D_800ED6A0[k][i]]) {
        D_800ED6A0[k][i] = 0;
        D_800EB878[k][i] = 1;
    }
    if (D_800ED67C[i] >= 26) {
        D_800EDB00[i] = 1;
    }
}

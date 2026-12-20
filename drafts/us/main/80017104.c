// 367 differences, first: +0x8 s8/s6 swap for hdr (global alloc); draft structure complete, GCC 2.8.1 (2.7.2 gives 1011)
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flg;
    MATRIX coord;
} GsCOORDINATE2;

typedef struct {
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;

typedef struct {
    u32 length;
    void *org;
    u32 offset;
    u32 point;
    void *tag;
} GsOT;

typedef struct {
    u8 pad[0x38];
    s32 unk38;
    s32 unk3C;
} S800EE5B8;

void func_80034DD0(SVECTOR *r, MATRIX *m);
void func_80034430(MATRIX *m, VECTOR *v);
void func_80034460(MATRIX *m, VECTOR *v);
void func_800345A0(MATRIX *m);
void func_800345D0(MATRIX *m);
void func_80034B10(SVECTOR *v0, VECTOR *v1, s32 *flag);
void func_800385E0(GsCOORDINATE2 *c, MATRIX *m);
void func_80036858(MATRIX *m);
void func_800388A0(GsCOORDINATE2 *c, MATRIX *m);
void func_8003682C(MATRIX *m);
void func_80039020(GsDOBJ2 *obj, GsOT *ot, s32 shift, u32 *scratch);

extern GsOT D_8005AC80[2];
extern u8 *D_8008BAB0;
extern s32 D_8008BAB4;
extern s32 D_8008BAB8;
extern s16 *D_8008BABC;
extern SVECTOR D_8008BAC8[2];
extern s16 *D_8008BAD8;
extern SVECTOR D_8008BB00[2];
extern s32 D_8008BB50;
extern GsDOBJ2 D_8008BB58[2][100];
extern s32 *D_8008C7D8;
extern SVECTOR D_8008C7E0[2][10];
extern VECTOR D_8008C880;
extern s32 D_8008C898;
extern s32 D_8008C89C;
extern SVECTOR D_8008C8A0[2];
extern MATRIX D_8008C8B0[];
extern s32 D_8008D030[2][60];
extern s32 D_8008D210[2][60];
extern s32 D_8008D3F0[2][60];
extern s16 D_8008D5E8[2];
extern u8 *D_8008D608;
extern s16 D_8008D688[2];
extern s16 D_8008D68C[2];
extern s32 D_8008D690;
extern s32 D_8008D694;
extern s16 *D_8008D698;
extern SVECTOR D_8008D6A0[2];
extern SVECTOR D_8008D6B0[2];
extern s32 D_8008D6C0;
extern s16 *D_8008D6C4;
extern s16 *D_8008D6E8;
extern u8 *D_8008D710;
extern s16 D_8008D768[2];
extern s32 D_8008D76C;
extern s16 D_800972FC;
extern S800EE5B8 D_800EE5B8[2];

void Model_PoseAndDraw(s32 arg0, s16 arg1, u8 *hdr, s32 arg3, s32 arg4) {
    MATRIX m10;
    MATRIX m30;
    SVECTOR v50;
    SVECTOR rot;
    VECTOR tr;
    VECTOR v70;
    MATRIX m80;
    MATRIX mA0;
    SVECTOR rotC0;
    s32 flag;
    s16 i;
    s16 a;
    s16 b;
    s16 c;
    s16 *rec;
    s16 *sv;
    s32 shift;
    s32 s;
    s32 off;
    u8 *t3;
    GsDOBJ2 *obj;
    S800EE5B8 *e;

    D_8008D710 = hdr;
    D_8008D76C = *(s32 *)(hdr + 0x94) + 1;
    D_8008D5E8[arg4] = *(s32 *)(hdr + D_8008D76C * 8 + 0x130);
    D_8008BAB8 = *(s32 *)(hdr + D_8008D76C * 8 + 0x98);
    D_8008D6E8 = (s16 *)(hdr + D_8008BAB8);
    D_8008D690 = *(s32 *)(hdr + D_8008D76C * 8 + 0x9C);
    D_8008C89C = *D_8008D6E8++;
    D_8008C898 = *(s32 *)(hdr + arg0 * 8 + 4);
    D_8008D694 = *(s32 *)(hdr + arg0 * 8);
    D_8008D68C[arg4] = D_8008C89C + D_8008D76C + 1;
    D_8008BAB4 = *(s32 *)(hdr + 0x90);
    D_8008C7D8 = (s32 *)(hdr + D_8008BAB4) + arg0;
    D_8008BAB4 = *D_8008C7D8;
    D_8008D608 = hdr + D_8008BAB4;
    sv = (s16 *)(D_8008D608 + arg1 * 12);
    rot.vx = sv[0];
    rot.vy = sv[1];
    rot.vz = sv[2];
    tr.vx = sv[3];
    tr.vy = sv[4];
    tr.vz = sv[5];
    D_8008D030[arg4][D_8008C89C] = tr.vx;
    D_8008D210[arg4][D_8008C89C] = tr.vy;
    D_8008D3F0[arg4][D_8008C89C] = tr.vz;
    D_8008BB50 = *(s16 *)(D_8008D608 + 0xA) - tr.vz;
    func_80034DD0(&rot, &D_8008C8B0[D_8008C89C]);
    func_80034430(&D_8008C8B0[D_8008C89C], &tr);

    for (i = 0; i < D_8008D76C; i++) {
        D_8008BAB4 = *(s32 *)(D_8008D710 + i * 8 + 0x98);
        D_8008C7D8 = (s32 *)(hdr + D_8008BAB4) + arg0;
        D_8008BAB4 = *D_8008C7D8;
        D_8008D608 = hdr + D_8008BAB4;
        sv = (s16 *)(D_8008D608 + arg1 * 6);
        rot.vx = sv[0];
        rot.vy = sv[1];
        rot.vz = sv[2];
        func_80034DD0(&rot, &(D_8008C8B0 + 1)[i + D_8008C89C]);
    }

    D_8008D6C0 = 0;
    for (i = 0; i < D_8008D690; i++) {
        rec = &D_8008D6E8[D_8008D6C0];
        v50.vx = rec[0];
        v50.vy = rec[1];
        v50.vz = rec[2];
        D_8008D6C0 += 6;
        a = rec[3];
        b = rec[4];
        c = rec[5];
        if (D_8008C89C < a && a < D_8008C89C + D_8008D76C + 1) {
            tr.vx = D_8008D030[arg4][c];
            tr.vy = D_8008D210[arg4][c];
            tr.vz = D_8008D3F0[arg4][c];
            func_80034430(&D_8008C8B0[a], &tr);
        } else if (a != D_8008C89C) {
            D_8008BAB0 = D_8008D694 + hdr + a * D_8008C898 * 6;
            sv = (s16 *)(D_8008BAB0 + arg1 * 6);
            rot.vx = sv[0];
            rot.vy = sv[1];
            rot.vz = sv[2];
            func_80034DD0(&rot, &D_8008C8B0[a]);
            tr.vx = D_8008D030[arg4][c];
            tr.vy = D_8008D210[arg4][c];
            tr.vz = D_8008D3F0[arg4][c];
            func_80034430(&D_8008C8B0[a], &tr);
        }
        func_800345A0(&D_8008C8B0[a]);
        func_800345D0(&D_8008C8B0[a]);
        func_80034B10(&v50, &v70, &flag);
        D_8008D030[arg4][b] = v70.vx;
        D_8008D210[arg4][b] = v70.vy;
        D_8008D3F0[arg4][b] = v70.vz;
        if (arg0 == 8) {
            e = &D_800EE5B8[arg4];
            if (e->unk3C == 9 && (e->unk38 == 9 || e->unk38 == 0x13)) {
                if (b == 0) {
                    off = 0;
                } else if (b == 2) {
                    off = 0x324;
                } else if (b == 0xF) {
                    off = 0x648;
                } else if (b == 0x12) {
                    off = 0x96C;
                } else {
                    continue;
                }
                D_8008BAB0 = hdr + off + 0x251E2;
                sv = (s16 *)(D_8008BAB0 + arg1 * 6);
                D_8008D030[arg4][b] = sv[0];
                D_8008D210[arg4][b] = sv[1];
                D_8008D3F0[arg4][b] = sv[2];
            }
        }
    }

    t3 = D_8008D710 + D_8008D76C * 8;
    D_8008BAB8 = *(s32 *)(t3 + arg0 * 4 + 0xD0);
    D_8008D6C4 = (s16 *)(hdr + D_8008BAB8 + arg1 * 6);
    D_8008BB00[arg4].vx = D_8008D6C4[0];
    D_8008BB00[arg4].vy = D_8008D6C4[1];
    D_8008BB00[arg4].vz = D_8008D6C4[2];
    D_8008BAB8 = *(s32 *)(t3 + arg0 * 4 + 0x100);
    D_8008BAD8 = (s16 *)(hdr + D_8008BAB8 + arg1 * 6);
    D_8008C8A0[arg4].vx = D_8008BAD8[0];
    D_8008C8A0[arg4].vy = D_8008BAD8[1];
    D_8008C8A0[arg4].vz = D_8008BAD8[2];
    for (i = 0; i < D_8008D5E8[arg4]; i++) {
        D_8008BAB8 = *(s32 *)(t3 + i * 0x30 + arg0 * 4 + 0x134);
        D_8008BABC = (s16 *)(hdr + D_8008BAB8 + arg1 * 6);
        D_8008C7E0[arg4][i].vx = *D_8008BABC++;
        D_8008C7E0[arg4][i].vy = -*D_8008BABC++;
        D_8008C7E0[arg4][i].vz = *D_8008BABC;
    }

    D_8008D6B0[arg4].vx = D_8008D030[arg4][0];
    D_8008D6B0[arg4].vy = D_8008D210[arg4][0];
    D_8008D6B0[arg4].vz = D_8008D3F0[arg4][0];
    D_8008BAC8[arg4].vx = -D_8008D030[arg4][2];
    D_8008BAC8[arg4].vy = D_8008D210[arg4][2];
    D_8008BAC8[arg4].vz = D_8008D3F0[arg4][2];

    obj = D_8008BB58[arg4];
    for (i = 0; i <= D_8008C89C; i++, obj++) {
        if (i == D_8008C89C) {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            func_80034DD0(&rot, &m10);
            if (D_8008D688[arg4] == 0) {
                D_8008D688[arg4] = 1;
                D_8008D768[arg4] = D_8008D210[arg4][D_8008C89C];
            }
            s = ((0x6A4 - D_8008D210[arg4][D_8008C89C]) << 12) / (0x6A4 - D_8008D768[arg4]);
            D_8008C880.vy = 0x1000;
            D_8008C880.vx = (s16)s;
            D_8008C880.vz = (s16)s;
            func_80034460(&m10, &D_8008C880);
            obj->coord2->coord = m10;
            obj->coord2->flg = 0;
            D_8008BAB8 = *(s32 *)(D_8008D710 + D_8008D76C * 8 + arg0 * 4 + 0xA0);
            D_8008D698 = (s16 *)(hdr + D_8008BAB8 + arg1 * 4);
            D_8008D6A0[arg4].vy = 0;
            D_8008D6A0[arg4].vx = D_8008D698[0];
            D_8008D6A0[arg4].vz = D_8008D698[1];
            obj->coord2->coord.t[0] = D_8008D698[0];
            obj->coord2->coord.t[1] = 0;
            obj->coord2->coord.t[2] = D_8008D698[1];
            func_800385E0(obj->coord2, &m30);
            func_80036858(&m30);
            func_800388A0(obj->coord2, &m30);
            func_8003682C(&m30);
            shift = 3;
        } else {
            D_8008BAB0 = D_8008D694 + hdr + i * D_8008C898 * 6;
            sv = (s16 *)(D_8008BAB0 + arg1 * 6);
            rot.vx = sv[0];
            rot.vy = sv[1];
            rot.vz = sv[2];
            func_80034DD0(&rot, &m10);
            obj->coord2->coord = m10;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = D_8008D030[arg4][i];
            obj->coord2->coord.t[1] = D_8008D210[arg4][i];
            obj->coord2->coord.t[2] = D_8008D3F0[arg4][i];
            func_800385E0(obj->coord2, &m30);
            func_80036858(&m30);
            func_800388A0(obj->coord2, &m30);
            func_8003682C(&m30);
            shift = 4;
        }
        func_80039020(obj, &D_8005AC80[D_800972FC], shift, (u32 *)0x1F800000);
    }

    rotC0.vx = 0;
    rotC0.vy = 0;
    rotC0.vz = 0;
    func_80034DD0(&rotC0, &m80);
    D_8008C880.vx = 0x1000;
    D_8008C880.vy = 0x1000;
    D_8008C880.vz = 0x1000;
    func_80034460(&m80, &D_8008C880);
    obj->coord2->coord = m80;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = 0;
    obj->coord2->coord.t[1] = 0;
    obj->coord2->coord.t[2] = 0;
    func_800385E0(obj->coord2, &mA0);
    func_80036858(&mA0);
    func_800388A0(obj->coord2, &mA0);
    func_8003682C(&mA0);
}

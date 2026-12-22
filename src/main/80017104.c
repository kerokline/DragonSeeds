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
    s16 x;
    s16 y;
    s16 z;
} S16V3;

typedef struct {
    S16V3 r;
    S16V3 t;
} RootPose;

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

extern GsOT gOt1[2];
extern u8 *D_8008BAB0;
extern s32 D_8008BAB4;
extern s32 D_8008BAB8;
extern s16 *D_8008BABC;
extern SVECTOR gModelReflectorPos[2];
extern s16 *D_8008BAD8;
extern SVECTOR gModelShotPos[2];
extern s32 D_8008BB50;
extern GsDOBJ2 D_8008BB58[2][100];
extern s32 *D_8008C7D8;
extern SVECTOR D_8008C7E0[2][10];
extern VECTOR D_8008C880;
extern s32 D_8008C898;
extern s32 D_8008C89C;
extern SVECTOR gModelHitPos[2];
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
extern SVECTOR gModelGroundPos[2];
extern SVECTOR gModelWeaponPos[2];
extern s32 D_8008D6C0;
extern s16 *D_8008D6C4;
extern s16 *D_8008D6E8;
extern s32 *D_8008D710;
extern s16 D_8008D768[2];
extern s32 D_8008D76C;
extern s16 D_800972FC;
#ifdef VERSION_JP
/* An object of JOB/VS.X. The VS map holds its name, so the exe uses the name
 * that splat gives to the JP address. */
#define D_800EE5B8 D_800EC130
#endif
extern S800EE5B8 D_800EE5B8[2];

static inline void Model_ResetCoord(GsDOBJ2 *obj) {
    MATRIX m;
    MATRIX ls;
    SVECTOR rot;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    func_80034DD0(&rot, &m);
    D_8008C880.vx = 0x1000;
    D_8008C880.vy = 0x1000;
    D_8008C880.vz = 0x1000;
    func_80034460(&m, &D_8008C880);
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = 0;
    obj->coord2->coord.t[1] = 0;
    obj->coord2->coord.t[2] = 0;
    func_800385E0(obj->coord2, &ls);
    func_80036858(&ls);
    func_800388A0(obj->coord2, &ls);
    func_8003682C(&ls);
}

void Model_PoseAndDraw(s32 arg0, s16 arg1, s32 *hdr, s32 arg3, s32 arg4) {
    MATRIX m10;
    MATRIX m30;
    SVECTOR v50;
    SVECTOR rot;
    VECTOR tr;
    VECTOR v70;
    s32 flag;
    s16 i;
    s16 j;
    s32 k;
    s16 a;
    s16 b;
    s16 c;
    s32 s;
    GsDOBJ2 *obj;

    D_8008D710 = hdr;
    D_8008D76C = hdr[0x25] + 1;
    D_8008D5E8[arg4] = hdr[D_8008D76C * 2 + 0x4C];
    D_8008BAB8 = hdr[D_8008D76C * 2 + 0x26];
    D_8008D6E8 = (s16 *)((u8 *)hdr + D_8008BAB8);
    D_8008D690 = hdr[D_8008D76C * 2 + 0x27];
    D_8008C89C = *D_8008D6E8++;
    D_8008C898 = hdr[arg0 * 2 + 1];
    D_8008D694 = hdr[arg0 * 2];
    D_8008D68C[arg4] = D_8008C89C + D_8008D76C + 1;
    D_8008BAB4 = hdr[0x24];
    D_8008C7D8 = (s32 *)(D_8008BAB4 + (s32)hdr) + arg0;
    D_8008BAB4 = *D_8008C7D8;
    D_8008D608 = (u8 *)(D_8008BAB4 + (s32)hdr);
    rot.vx = ((RootPose *)D_8008D608)[arg1].r.x;
    rot.vy = ((RootPose *)D_8008D608)[arg1].r.y;
    rot.vz = ((RootPose *)D_8008D608)[arg1].r.z;
    tr.vx = ((RootPose *)D_8008D608)[arg1].t.x;
    tr.vy = ((RootPose *)D_8008D608)[arg1].t.y;
    tr.vz = ((RootPose *)D_8008D608)[arg1].t.z;
    D_8008D030[arg4][D_8008C89C] = tr.vx;
    D_8008D210[arg4][D_8008C89C] = tr.vy;
    D_8008D3F0[arg4][D_8008C89C] = tr.vz;
    D_8008BB50 = ((RootPose *)D_8008D608)->t.z - tr.vz;
    func_80034DD0(&rot, &D_8008C8B0[D_8008C89C]);
    func_80034430(&D_8008C8B0[D_8008C89C], &tr);

    for (j = 0; j < D_8008D76C; j++) {
        D_8008BAB4 = D_8008D710[j * 2 + 0x26];
        D_8008C7D8 = (s32 *)(D_8008BAB4 + (s32)hdr) + arg0;
        D_8008BAB4 = *D_8008C7D8;
        D_8008D608 = (u8 *)(D_8008BAB4 + (s32)hdr);
        rot.vx = ((S16V3 *)D_8008D608)[arg1].x;
        rot.vy = ((S16V3 *)D_8008D608)[arg1].y;
        rot.vz = ((S16V3 *)D_8008D608)[arg1].z;
        func_80034DD0(&rot, &(D_8008C8B0 + 1)[j + D_8008C89C]);
    }

    D_8008D6C0 = 0;
    for (i = 0; i < D_8008D690; i++) {
        v50.vx = D_8008D6E8[D_8008D6C0];
        v50.vy = D_8008D6E8[D_8008D6C0 + 1];
        v50.vz = D_8008D6E8[D_8008D6C0 + 2];
        a = D_8008D6E8[D_8008D6C0 + 3];
        b = D_8008D6E8[D_8008D6C0 + 4];
        c = D_8008D6E8[D_8008D6C0 + 5];
        D_8008D6C0 += 6;
        if (D_8008C89C < a && a < D_8008C89C + D_8008D76C + 1) {
            tr.vx = D_8008D030[arg4][c];
            tr.vy = D_8008D210[arg4][c];
            tr.vz = D_8008D3F0[arg4][c];
            func_80034430(&D_8008C8B0[a], &tr);
        } else if (a != D_8008C89C) {
            D_8008BAB0 = (u8 *)(D_8008D694 + (s32)hdr + a * D_8008C898 * 6);
            rot.vx = ((S16V3 *)D_8008BAB0)[arg1].x;
            rot.vy = ((S16V3 *)D_8008BAB0)[arg1].y;
            rot.vz = ((S16V3 *)D_8008BAB0)[arg1].z;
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
            if (D_800EE5B8[arg4].unk3C == 9 && (D_800EE5B8[arg4].unk38 == 9 || D_800EE5B8[arg4].unk38 == 0x13)) {
                if (b == 0) {
                    a = 0;
                } else if (b == 2) {
                    a = 0x324;
                } else if (b == 0xF) {
                    a = 0x648;
                } else if (b == 0x12) {
                    a = 0x96C;
                } else {
                    continue;
                }
                D_8008BAB0 = (u8 *)hdr + (a + 0x251E2);
                D_8008D030[arg4][b] = ((S16V3 *)D_8008BAB0)[arg1].x;
                D_8008D210[arg4][b] = ((S16V3 *)D_8008BAB0)[arg1].y;
                D_8008D3F0[arg4][b] = ((S16V3 *)D_8008BAB0)[arg1].z;
            }
        }
    }

    D_8008BAB8 = (&D_8008D710[D_8008D76C * 2])[arg0 + 0x34];
    D_8008D6C4 = (s16 *)((u8 *)hdr + D_8008BAB8 + arg1 * 6);
    gModelShotPos[arg4].vx = D_8008D6C4[0];
    gModelShotPos[arg4].vy = D_8008D6C4[1];
    gModelShotPos[arg4].vz = D_8008D6C4[2];
    D_8008BAB8 = (&D_8008D710[D_8008D76C * 2])[arg0 + 0x40];
    D_8008BAD8 = (s16 *)((u8 *)hdr + D_8008BAB8 + arg1 * 6);
    gModelHitPos[arg4].vx = D_8008BAD8[0];
    gModelHitPos[arg4].vy = D_8008BAD8[1];
    gModelHitPos[arg4].vz = D_8008BAD8[2];
    for (i = 0; i < D_8008D5E8[arg4]; i++) {
        k = i * 48;
        D_8008BAB8 = ((s32 *)((s32)&D_8008D710[D_8008D76C * 2] + k))[arg0 + 0x4D];
        D_8008BABC = (s16 *)((u8 *)hdr + D_8008BAB8 + arg1 * 6);
        D_8008C7E0[arg4][i].vx = *D_8008BABC++;
        D_8008C7E0[arg4][i].vy = -*D_8008BABC++;
        D_8008C7E0[arg4][i].vz = *D_8008BABC;
    }

    gModelWeaponPos[arg4].vx = D_8008D030[arg4][0];
    gModelWeaponPos[arg4].vy = D_8008D210[arg4][0];
    gModelWeaponPos[arg4].vz = D_8008D3F0[arg4][0];
    gModelReflectorPos[arg4].vx = -D_8008D030[arg4][2];
    gModelReflectorPos[arg4].vy = D_8008D210[arg4][2];
    gModelReflectorPos[arg4].vz = D_8008D3F0[arg4][2];

    for (i = 0, obj = D_8008BB58[arg4]; i <= D_8008C89C; obj++, i++) {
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
            D_8008BAB8 = (&D_8008D710[D_8008D76C * 2])[arg0 + 0x28];
            D_8008D698 = (s16 *)(D_8008BAB8 + (s32)hdr + arg1 * 4);
            gModelGroundPos[arg4].vx = D_8008D698[0];
            gModelGroundPos[arg4].vy = 0;
            gModelGroundPos[arg4].vz = D_8008D698[1];
            obj->coord2->coord.t[0] = D_8008D698[0];
            obj->coord2->coord.t[1] = 0;
            obj->coord2->coord.t[2] = D_8008D698[1];
            func_800385E0(obj->coord2, &m30);
            func_80036858(&m30);
            func_800388A0(obj->coord2, &m30);
            func_8003682C(&m30);
            func_80039020(obj, &gOt1[D_800972FC], 3, (u32 *)0x1F800000);
        } else {
            D_8008BAB0 = (u8 *)(D_8008D694 + (s32)hdr + i * D_8008C898 * 6);
            rot.vx = ((S16V3 *)D_8008BAB0)[arg1].x;
            rot.vy = ((S16V3 *)D_8008BAB0)[arg1].y;
            rot.vz = ((S16V3 *)D_8008BAB0)[arg1].z;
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
            func_80039020(obj, &gOt1[D_800972FC], 4, (u32 *)0x1F800000);
        }
    }

    Model_ResetCoord(obj);
}

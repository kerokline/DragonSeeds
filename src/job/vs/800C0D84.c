#include "common.h"

/* PsyQ libgte/libgs layouts. */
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
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    GsCOORDINATE2 *super;
} GsRVIEW2;

typedef struct {
    SVECTOR rot;
    VECTOR pos;
} Struct_800EDBE0;

typedef struct {
    s32 unk0[6];
} Struct_800FBA10;

void func_80034DD0(SVECTOR *arg0, MATRIX *arg1);
void func_800343E0(MATRIX *arg0, VECTOR *arg1, VECTOR *arg2);
void func_80036790(GsCOORDINATE2 *arg0, GsCOORDINATE2 *arg1);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 func_80035060(s32 arg0, s32 arg1);

extern Struct_800EDBE0 D_800EDBE0;
extern VECTOR D_800EDB48;
extern GsRVIEW2 D_8008A790;
extern GsCOORDINATE2 D_80091E98;
extern s32 D_8008D624;
extern Struct_800FBA10 D_800FBA10;

/* US 0x800C0D84 */
void func_800C0D84(void) {
    MATRIX m;
    MATRIX m2;
    GsCOORDINATE2 coord;
    s32 a;
    s32 dx;
    s32 dz;

    func_80034DD0(&D_800EDBE0.rot, &m);
    func_800343E0(&m, &D_800EDBE0.pos, &D_800EDB48);
    D_8008A790.vpx = D_800EDB48.vx + D_8008A790.vrx;
    D_8008A790.vpy = D_800EDB48.vy + D_8008A790.vry;
    D_8008A790.vpz = D_800EDB48.vz + D_8008A790.vrz;
    func_80036790(&D_80091E98, &coord);
    coord.coord.t[0] = D_8008A790.vpx;
    coord.coord.t[1] = D_8008A790.vpy;
    coord.coord.t[2] = D_8008A790.vpz;
    func_800385E0(&coord, &m);
    coord.flg = 0;
    coord.coord.t[0] = D_8008A790.vrx;
    coord.coord.t[1] = D_8008A790.vry;
    coord.coord.t[2] = D_8008A790.vrz;
    func_800385E0(&coord, &m2);
    dx = m.t[0] - m2.t[0];
    dz = m.t[2] - m2.t[2];
    a = func_80035060(dz, dx);
    D_8008D624 = a & 0xFFF;
    D_8008A790.super = &D_80091E98;
    D_800FBA10.unk0[0] = m.t[0];
    D_800FBA10.unk0[1] = m.t[1];
    D_800FBA10.unk0[2] = m.t[2];
    D_800FBA10.unk0[3] = m2.t[0];
    D_800FBA10.unk0[4] = m2.t[1];
    D_800FBA10.unk0[5] = m2.t[2];
}

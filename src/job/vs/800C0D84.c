#include "common.h"
#include "exe.h"

typedef struct {
    SVECTOR rot;
    VECTOR pos;
} Struct_800EDBE0;

typedef struct {
    s32 unk0[6];
} Struct_800FBA10;

void RotMatrixZYX(SVECTOR *arg0, MATRIX *arg1);
void ApplyMatrix(MATRIX *arg0, VECTOR *arg1, VECTOR *arg2);
void GsInitCoordinate2(GsCOORDINATE2 *arg0, GsCOORDINATE2 *arg1);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 ratan2(s32 arg0, s32 arg1);

extern Struct_800EDBE0 gCamOrbit;
extern VECTOR D_800EDB48;
extern Struct_800FBA10 D_800FBA10;

/* US 0x800C0D84 */
void Cam_ApplyOrbit(void) {
    MATRIX m;
    MATRIX m2;
    GsCOORDINATE2 coord;
    s32 a;
    s32 dx;
    s32 dz;

    RotMatrixZYX(&gCamOrbit.rot, &m);
    ApplyMatrix(&m, &gCamOrbit.pos, &D_800EDB48);
    gCamView.vpx = D_800EDB48.vx + gCamView.vrx;
    gCamView.vpy = D_800EDB48.vy + gCamView.vry;
    gCamView.vpz = D_800EDB48.vz + gCamView.vrz;
    GsInitCoordinate2(&gModelCoords[2], &coord);
    coord.coord.t[0] = gCamView.vpx;
    coord.coord.t[1] = gCamView.vpy;
    coord.coord.t[2] = gCamView.vpz;
    GsGetLw(&coord, &m);
    coord.flg = 0;
    coord.coord.t[0] = gCamView.vrx;
    coord.coord.t[1] = gCamView.vry;
    coord.coord.t[2] = gCamView.vrz;
    GsGetLw(&coord, &m2);
    dx = m.t[0] - m2.t[0];
    dz = m.t[2] - m2.t[2];
    a = ratan2(dz, dx);
    D_8008D610[5] = a & 0xFFF;
    gCamView.super = &gModelCoords[2];
    D_800FBA10.unk0[0] = m.t[0];
    D_800FBA10.unk0[1] = m.t[1];
    D_800FBA10.unk0[2] = m.t[2];
    D_800FBA10.unk0[3] = m2.t[0];
    D_800FBA10.unk0[4] = m2.t[1];
    D_800FBA10.unk0[5] = m2.t[2];
}

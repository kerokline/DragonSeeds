#include "vs.h"

void RotMatrixZYX(SVECTOR *arg0, MATRIX *arg1);
void ApplyMatrix(MATRIX *arg0, SVECTOR *arg1, VECTOR *arg2);
void GsInitCoordinate2(GsCOORDINATE2 *arg0, GsCOORDINATE2 *arg1);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 ratan2(s32 arg0, s32 arg1);

/* US 0x800C0D84 */
void Cam_ApplyOrbit(void) {
    MATRIX m;
    MATRIX m2;
    GsCOORDINATE2 coord;
    s32 a;
    s32 dx;
    s32 dz;

    RotMatrixZYX(&gCamOrbit.rot, &m);
    ApplyMatrix(&m, &gCamOrbit.pos, &gCamOrbitOffset);
    gCamView.vpx = gCamOrbitOffset.vx + gCamView.vrx;
    gCamView.vpy = gCamOrbitOffset.vy + gCamView.vry;
    gCamView.vpz = gCamOrbitOffset.vz + gCamView.vrz;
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
    gBattleState[5] = a & 0xFFF;
    gCamView.super = &gModelCoords[2];
    gCamLine.unk0 = m.t[0];
    gCamLine.unk4 = m.t[1];
    gCamLine.unk8 = m.t[2];
    gCamLine.unkC = m2.t[0];
    gCamLine.unk10 = m2.t[1];
    gCamLine.unk14 = m2.t[2];
}

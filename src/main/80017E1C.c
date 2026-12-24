#include "common.h"
#include "exe.h"

void RotMatrixZYX(SVECTOR *r, MATRIX *m);
void ScaleMatrix(MATRIX *m, VECTOR *v);
void GsGetLw(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLightMatrix(MATRIX *m);
void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLsMatrix(MATRIX *m);

/* US 0x80017E1C */
void Model_SetObjPos(GsDOBJ2 *obj, s32 x, s32 y, s32 z) {
    MATRIX m;
    MATRIX lm;
    SVECTOR r;

    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixZYX(&r, &m);
    gModelScale.vx = 0x1000;
    gModelScale.vy = 0x1000;
    gModelScale.vz = 0x1000;
    ScaleMatrix(&m, &gModelScale);
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = x;
    obj->coord2->coord.t[1] = y;
    obj->coord2->coord.t[2] = z;
    GsGetLw(obj->coord2, &lm);
    GsSetLightMatrix(&lm);
    GsGetLs(obj->coord2, &lm);
    GsSetLsMatrix(&lm);
}

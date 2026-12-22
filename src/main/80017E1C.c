#include "common.h"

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
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;

void func_80034DD0(SVECTOR *r, MATRIX *m);
void func_80034460(MATRIX *m, VECTOR *v);
void func_800385E0(GsCOORDINATE2 *c, MATRIX *m);
void func_80036858(MATRIX *m);
void func_800388A0(GsCOORDINATE2 *c, MATRIX *m);
void func_8003682C(MATRIX *m);
extern VECTOR D_8008C880;

/* US 0x80017E1C */
void Model_SetObjPos(GsDOBJ2 *obj, s32 x, s32 y, s32 z) {
    MATRIX m;
    MATRIX lm;
    SVECTOR r;

    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    func_80034DD0(&r, &m);
    D_8008C880.vx = 0x1000;
    D_8008C880.vy = 0x1000;
    D_8008C880.vz = 0x1000;
    func_80034460(&m, &D_8008C880);
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = x;
    obj->coord2->coord.t[1] = y;
    obj->coord2->coord.t[2] = z;
    func_800385E0(obj->coord2, &lm);
    func_80036858(&lm);
    func_800388A0(obj->coord2, &lm);
    func_8003682C(&lm);
}

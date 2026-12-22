#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    void *super;
    void *sub;
} GsCOORDINATE2;

typedef struct {
    s32 vx, vy, vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz;
    s16 pad;
} SVECTOR;

MATRIX *func_80035BA0(SVECTOR *r, MATRIX *m);

/* US 0x80051714 */
void Shot_SetRotation(SVECTOR *rot, GsCOORDINATE2 *c) {
    MATRIX m;

    m.t[0] = c->coord.t[0];
    m.t[1] = c->coord.t[1];
    m.t[2] = c->coord.t[2];
    func_80035BA0(rot, &m);
    c->coord = m;
    c->flg = 0;
}

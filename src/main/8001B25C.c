#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flg;
    MATRIX coord;
} GsCOORDINATE2;

void func_80034DD0(void *r, MATRIX *m);

/* US 0x8001B25C */
void Coord_SetRotation(void *r, GsCOORDINATE2 *c) {
    MATRIX m;

    m.t[0] = c->coord.t[0];
    m.t[1] = c->coord.t[1];
    m.t[2] = c->coord.t[2];
    func_80034DD0(r, &m);
    c->coord = m;
    c->flg = 0;
}

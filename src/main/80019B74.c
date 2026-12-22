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
    u32 attribute;
    GsCOORDINATE2 *coord2;
    void *tmd;
    u32 id;
} GsDOBJ2;

void Model_MoveTexRows(s32 *p);
void func_80037280(u32 *p);
void func_80038E90(u32 *tmd, GsDOBJ2 *obj, s32 n);
extern u32 *D_80051EF4[];
extern u32 *D_80051F04[];
extern u32 *D_80051F14[];
extern GsDOBJ2 D_8008BB58[][100];
extern GsCOORDINATE2 D_8008D8F8[][100];
extern s32 D_80092068[];

/* US 0x80019B74 */
void Model_LinkObjects(s32 pl, s32 hide0, s32 hide2) {
    u32 *p;
    s32 i;
    s32 n;
    GsDOBJ2 *o;
    s32 cnt;

    if (pl == 1) {
        Model_MoveTexRows((s32 *)0x8010B008);
        Model_MoveTexRows((s32 *)0x80119008);
        Model_MoveTexRows((s32 *)0x80119A88);
        Model_MoveTexRows((s32 *)0x8011A008);
    }
    p = D_80051EF4[pl];
    i = 0;
    p++;
    func_80037280(p);
    p++;
    n = *p;
    p++;
    for (; i < n; i++) {
        func_80038E90(p, &D_8008BB58[pl][i], i);
    }
    i = 0;
    o = D_8008BB58[pl];
    for (; i <= n; i++) {
        o->coord2 = &D_8008D8F8[pl][i];
        o->attribute = 0x80000000;
        o++;
    }
    i = 0;
    cnt = D_80051EF4[pl][2];
    D_80092068[pl] = cnt;
    for (; i < D_80092068[pl]; i++) {
        D_8008BB58[pl][i].attribute &= 0x7FFFFFFF;
    }
    p = D_80051F04[pl];
    p++;
    func_80037280(p);
    func_80038E90(p + 2, &D_8008BB58[pl][0], 0);
    p = D_80051F04[pl + 2];
    p++;
    func_80037280(p);
    func_80038E90(p + 2, &D_8008BB58[pl][1], 0);
    if (hide0) {
        D_8008BB58[pl][0].attribute = 0x80000000;
        D_8008BB58[pl][1].attribute = 0x80000000;
    }
    p = D_80051F14[pl];
    p++;
    func_80037280(p);
    func_80038E90(p + 2, &D_8008BB58[pl][2], 0);
    if (hide2) {
        D_8008BB58[pl][2].attribute = 0x80000000;
    }
}

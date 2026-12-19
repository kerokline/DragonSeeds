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
    s16 vx, vy, vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    void *super;
} GsRVIEW2;

s32 func_80037F40(GsRVIEW2 *view);

extern GsRVIEW2 D_8009D658;
extern u16 D_8009D6D8;

typedef struct {
    u32 attribute;
    GsCOORDINATE2 *coord2;
    void *tmd;
    u32 id;
} GsDOBJ2;

s32 func_800512F0(s32 hold);
void func_800385E0(GsCOORDINATE2 *c, MATRIX *m);
void func_80036858(MATRIX *m);
void func_800388A0(GsCOORDINATE2 *c, MATRIX *m);
void func_8003682C(MATRIX *m);
void func_80039020(GsDOBJ2 *obj, void *ot, s32 shift, void *scratch);
#ifdef VERSION_JP
/* JP counts the objects in a u32, and keeps its own frame counter in
   place of hold. */
extern u32 D_8009D700;
extern s32 D_80097DF8_jp;
#define HOLD D_80097DF8_jp
#else
extern u8 D_8009D700;
#define HOLD hold
#endif
extern GsDOBJ2 D_8009D6E0[];

/* US 0x80051548 */
s32 func_80051548(void *ot, u16 shift, s32 hold) {
    MATRIX m;
    s32 i;
    GsDOBJ2 *obj;

    if (D_8009D6D8 == 0 || func_800512F0(HOLD) == 0) {
        return 0;
    }
    func_80037F40(&D_8009D658);
    obj = D_8009D6E0;
    for (i = 0; i < D_8009D700; obj++, i++) {
        if (D_8009D6D8 == 0) {
            func_800385E0(obj->coord2, &m);
        }
        func_80036858(&m);
        func_800388A0(obj->coord2, &m);
        func_8003682C(&m);
        func_80039020(obj, ot, 14 - shift, (void *)0x1F800000);
    }
#ifdef VERSION_JP
    D_80097DF8_jp++;
    if (D_8009D6D8 != 0) {
        D_8009D6D8--;
    }
#else
    if (D_8009D6D8 != 0 && hold == 0) {
        D_8009D6D8--;
    }
#endif
    return 1;
}

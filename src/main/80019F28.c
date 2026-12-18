#include "common.h"

typedef struct {
    u8 unk0[0x50];
} GsCOORDINATE2;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void func_80036790(GsCOORDINATE2 *super, GsCOORDINATE2 *base);
extern GsCOORDINATE2 D_80091DF8[];
extern GsCOORDINATE2 D_8008D8F8[];
extern SVECTOR D_80092028[];
extern SVECTOR D_80092058;

/* US 0x80019F28 */
void func_80019F28(void) {
    s32 i;

    func_80036790(0, &D_80091DF8[2]);
    func_80036790(&D_80091DF8[2], &D_80091DF8[0]);
    func_80036790(&D_80091DF8[0], &D_80091DF8[4]);
    func_80036790(&D_80091DF8[2], &D_80091DF8[1]);
    func_80036790(&D_80091DF8[1], &D_80091DF8[5]);
    for (i = 0; i < 100; i++) {
        func_80036790(&D_80091DF8[0], &D_8008D8F8[i]);
        func_80036790(&D_80091DF8[1], &D_8008D8F8[i + 100]);
    }
    D_80092058.vz = 0;
    D_80092058.vy = 0;
    D_80092058.vx = 0;
    D_80092028[0] = D_80092058;
    D_80092028[1] = D_80092058;
    D_80092028[2] = D_80092058;
    D_80092028[3] = D_80092058;
}

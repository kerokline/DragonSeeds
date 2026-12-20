#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Slot;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 unk0[0x50];
} GsCOORDINATE2;

void func_8001B25C(SVECTOR *r, GsCOORDINATE2 *c);
void Model_PoseAndDraw(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4);
extern SVECTOR D_80092028[];
extern GsCOORDINATE2 D_80091DF8[];
extern Slot D_80093238[];
extern void *D_80051EEC[];
extern void *D_80051EFC[];
extern s32 gPadPaused;

/* US 0x80019E44 */
void func_80019E44(s32 i, s32 hold) {
    func_8001B25C(&D_80092028[i], &D_80091DF8[i]);
    Model_PoseAndDraw(D_80093238[i].unk0, D_80093238[i].unk4, D_80051EEC[i], D_80051EFC[i], i);
#ifdef VERSION_JP
    if (hold == 0) { /* JP does not test gPadPaused. */
#else
    if (hold == 0 && gPadPaused == 0) {
#endif
        if (++D_80093238[i].unk4 >= D_80093238[i].unk8) {
            D_80093238[i].unk4 = 0;
        }
    }
}

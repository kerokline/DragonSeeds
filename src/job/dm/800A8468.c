#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s32 unk0[2];
    s32 unk8;
    s32 unkC[2];
    s32 unk14;
    Rect unk18[2];
    s32 unk28;
    Rect unk2C;
    s32 unk34;
} S2880;

extern S2880 D_800C2880;
extern s32 D_80094BE4;
void func_80030080(void);
void func_800A8CFC(s32, s32);
void func_80046F18(Rect *, s32);

/* US 0x800A8468 (JOB/DM.X) */
void func_800A8468(void) {
    Rect rect;
    s32 id;

    if (D_80094BE4 != 0) {
        func_80030080();
        D_80094BE4 = 0;
    }
    id = D_800C2880.unk14;
    rect = D_800C2880.unk2C;
    D_800C2880.unk14 = D_800C2880.unk14 == 0;
    D_800C2880.unk2C.x += D_800C2880.unk2C.w;
    if (D_800C2880.unk2C.x < D_800C2880.unk18[D_800C2880.unk28].x + D_800C2880.unk18[D_800C2880.unk28].w) {
        func_800A8CFC(D_800C2880.unkC[D_800C2880.unk14], (D_800C2880.unk2C.w * D_800C2880.unk2C.h) / 2);
    } else {
        D_800C2880.unk34 = 1;
        D_800C2880.unk28 = D_800C2880.unk28 == 0;
        D_800C2880.unk2C.x = D_800C2880.unk18[D_800C2880.unk28].x;
        D_800C2880.unk2C.y = D_800C2880.unk18[D_800C2880.unk28].y;
    }
    func_80046F18(&rect, D_800C2880.unkC[id]);
}

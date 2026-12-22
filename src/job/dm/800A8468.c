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

extern S2880 gMovie;
extern s32 D_80094BE4;
void func_80030080(void);
void Mdec_ReceiveImage(s32, s32);
void func_80046F18(Rect *, s32);

/* US 0x800A8468 (JOB/DM.X) */
void Movie_OnSliceDone(void) {
    Rect rect;
    s32 id;

    if (D_80094BE4 != 0) {
        func_80030080();
        D_80094BE4 = 0;
    }
    id = gMovie.unk14;
    rect = gMovie.unk2C;
    gMovie.unk14 = gMovie.unk14 == 0;
    gMovie.unk2C.x += gMovie.unk2C.w;
    if (gMovie.unk2C.x < gMovie.unk18[gMovie.unk28].x + gMovie.unk18[gMovie.unk28].w) {
        Mdec_ReceiveImage(gMovie.unkC[gMovie.unk14], (gMovie.unk2C.w * gMovie.unk2C.h) / 2);
    } else {
        gMovie.unk34 = 1;
        gMovie.unk28 = gMovie.unk28 == 0;
        gMovie.unk2C.x = gMovie.unk18[gMovie.unk28].x;
        gMovie.unk2C.y = gMovie.unk18[gMovie.unk28].y;
    }
    func_80046F18(&rect, gMovie.unkC[id]);
}

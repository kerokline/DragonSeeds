#include "dm.h"

void StCdInterrupt(void);
void Mdec_ReceiveImage(void *, s32);
void LoadImage(RECT *, void *);

/* US 0x800A8468 (JOB/DM.X) */
void Movie_OnSliceDone(void) {
    RECT rect;
    s32 id;

    if (StCdIntrFlag != 0) {
        StCdInterrupt();
        StCdIntrFlag = 0;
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
    LoadImage(&rect, gMovie.unkC[id]);
}

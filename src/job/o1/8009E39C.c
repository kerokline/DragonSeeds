#include "o1.h"

extern s32 gPadPaused;
extern s32 gFrameCount;

s32 Rng_Range(s32 arg0);

/* US 0x8009E39C (JOB/O1.X) */
void Dlg_AnimateFace(s32 arg0) {
    s32 t;

#ifndef VERSION_JP
    /* JP has no test of gPadPaused. */
    if (gPadPaused == 0) {
#endif
        if (gDlgWork.unk8 != gDlgWork.unkC && gDlgWork.unk14 == 0) {
            s32 *p;
            t = gFrameCount & 3;
            if (t == 0) {
                s32 v;
                p = D_8009E738;
                v = p[2] + 1;
                t = v & 0xF;
                p[2] = v;
                if (t >= 3) {
                    p[2] = 0;
                }
            }
        } else {
            s32 *q;
            t = gFrameCount & 3;
            if (t == 0) {
                q = D_8009E738;
                q[2] = 0;
                if (Rng_Range(0x14) == 0) {
                    q[2] = 0x10;
                }
            }
        }
#ifndef VERSION_JP
    }
#endif
}

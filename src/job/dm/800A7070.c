#include "dm.h"

s32 Rng_Range(s32 arg0);

/* US 0x800A7070 (JOB/DM.X). The same code as JOB/O1.X 0x8009E39C. */
void Dlg_AnimateFace(void) {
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
                p = gDmVars;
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
                q = gDmVars;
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

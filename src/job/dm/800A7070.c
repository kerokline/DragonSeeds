#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} D_800C2658_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} D_800C2708_t;

extern s32 gPadPaused;
extern D_800C2658_t gDlgWork;
extern D_800C2708_t gDmVars;
extern s32 gFrameCount;

s32 Rng_Range(s32 arg0);

/* US 0x800A7070 (JOB/DM.X). The same code as JOB/O1.X 0x8009E39C. */
void Dlg_AnimateFace(void) {
    s32 t;

#ifndef VERSION_JP
    /* JP has no test of gPadPaused. */
    if (gPadPaused == 0) {
#endif
        if (gDlgWork.unk8 != gDlgWork.unkC && gDlgWork.unk14 == 0) {
            D_800C2708_t *p;
            t = gFrameCount & 3;
            if (t == 0) {
                s32 v;
                p = &gDmVars;
                v = p->unk8 + 1;
                t = v & 0xF;
                p->unk8 = v;
                if (t >= 3) {
                    p->unk8 = 0;
                }
            }
        } else {
            D_800C2708_t *q;
            t = gFrameCount & 3;
            if (t == 0) {
                q = &gDmVars;
                q->unk8 = 0;
                if (Rng_Range(0x14) == 0) {
                    q->unk8 = 0x10;
                }
            }
        }
#ifndef VERSION_JP
    }
#endif
}

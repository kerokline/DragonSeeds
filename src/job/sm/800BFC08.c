#include "common.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} UnkD128;

extern s32 gPadPaused;
extern s32 gFrameCount;
extern UnkD128 gDlgTextState;
extern UnkD128 D_8010D230;

/* US steps the counters only when gPadPaused is 0. JP always steps them. */
#ifdef VERSION_JP
#define STEP_ON 1
#else
#define STEP_ON (gPadPaused == 0)
#endif

/* US 0x800BFC08 */
void Dlg_AnimateFace(void) {
    s32 t;

    if (STEP_ON) {
        if (gDlgTextState.unk8 != gDlgTextState.unkC && gDlgTextState.unk14 == 0) {
            t = gFrameCount & 3;
            if (t == 0) {
                D_8010D230.unk8++;
                t = D_8010D230.unk8 & 0xF;
                if (t >= 3) {
                    D_8010D230.unk8 = 0;
                }
            }
        } else {
            t = gFrameCount & 3;
            if (t == 0) {
                D_8010D230.unk8 = 0;
                if (Rng_Range(20) == 0) {
                    D_8010D230.unk8 = 16;
                }
            }
        }
    }
}

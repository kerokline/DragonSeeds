#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);

/* US 0x800CC870 */
void Reception_Leave(void) {
    if (gReceptionStep < 0 && gFade.unk6 == 0) {
        gReceptionStep &= 0x7FFFFFFF;
        gDlgText = gReceptionLeaveText;
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if ((gPadPressed & 0x60) && gDlgTextDone != 0) {
#else
    if (gDlgLineDone != 0 && gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if ((gPadPressed & 0x80) && gDlgTextDone != 0) {
#endif
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            }
        } else if (gDlgTextDone != 0) {
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            gSmScene.w = 0x10001;
        }
    }
}

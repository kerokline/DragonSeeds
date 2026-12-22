#include "common.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);

extern s32 gReceptionStep;
extern s16 gFade[];
extern void *gDlgText;
extern u8 D_80101AE8[];
extern u8 gDlgLineDone;
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern s32 D_8008A778;

/* US 0x800CC870 */
void Reception_Leave(void) {
    if (gReceptionStep < 0 && gFade[3] == 0) {
        gReceptionStep &= 0x7FFFFFFF;
        gDlgText = D_80101AE8;
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (gFade[3] == 0) {
        if (gFade[0] == 0) {
            if ((gPadPressed & 0x60) && gDlgTextDone != 0) {
#else
    if (gDlgLineDone != 0 && gFade[3] == 0) {
        if (gFade[0] == 0) {
            if ((gPadPressed & 0x80) && gDlgTextDone != 0) {
#endif
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            }
        } else if (gDlgTextDone != 0) {
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8008A778 = 0x10001;
        }
    }
}

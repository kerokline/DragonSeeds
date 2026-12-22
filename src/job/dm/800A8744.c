#include "common.h"

extern s32 gMoviePlaying;
extern s32 gMovieDone;
void SsSetSerialVol(s32, s32, s32);
void Mdec_SetOutCallback(s32);
void StUnSetRing(void);
s32 CdControlB(s32, s32, s32);

/* US 0x800A8744 (JOB/DM.X) */
s32 Movie_Stop(void) {
    s32 ret;

    gMoviePlaying = 0;
    SsSetSerialVol(0, 0, 0);
    Mdec_SetOutCallback(0);
    StUnSetRing();
    ret = CdControlB(9, 0, 0);
    if (ret == 0) {
        ret = gMovieDone != 0;
    }
    return ret;
}

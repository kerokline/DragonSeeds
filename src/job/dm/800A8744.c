#include "common.h"

extern s32 gMoviePlaying;
extern s32 gMovieDone;
void func_80024EE0(s32, s32, s32);
void Mdec_SetOutCallback(s32);
void func_8002FCB0(void);
s32 func_8002CE5C(s32, s32, s32);

/* US 0x800A8744 (JOB/DM.X) */
s32 Movie_Stop(void) {
    s32 ret;

    gMoviePlaying = 0;
    func_80024EE0(0, 0, 0);
    Mdec_SetOutCallback(0);
    func_8002FCB0();
    ret = func_8002CE5C(9, 0, 0);
    if (ret == 0) {
        ret = gMovieDone != 0;
    }
    return ret;
}

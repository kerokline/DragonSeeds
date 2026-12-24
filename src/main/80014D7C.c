#include "common.h"
#include "exe.h"

void Snd_ResumeXa(void);
void Snd_StopAllVoices(void);
void Snd_PauseBgm(s32 arg0);
void Snd_ResumeBgm(s32 arg0);
void Snd_StopXa(void);
void printf(u8 *arg0);

/* US 0x80014D7C */
void Snd_UpdatePause(void) {
    if (gPadPaused != D_8008A84C) {
        if (gPadPaused == 0) {
            printf(D_800100A0);
            D_8005AC48 &= 3;
            if (D_8005AC48 & 1) {
                Snd_ResumeXa();
            }
            if (D_8005AC48 & 2) {
                Snd_ResumeBgm(0);
            }
            D_8005AC48 = 0;
        } else {
            D_8005AC48 = gSndActive;
            printf(D_800100B0);
            Snd_StopXa();
            Snd_PauseBgm(0);
            Snd_StopAllVoices();
        }
    }
    D_8008A84C = gPadPaused;
}

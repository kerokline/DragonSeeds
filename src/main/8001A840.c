#include "common.h"

void SsSeqSetDecrescendo(s16 arg0, u8 arg1, s32 arg2);
void SsSeqSetCrescendo(s16 arg0, u8 arg1, s32 arg2);
extern s32 gSndActive;
extern u8 D_8008A719;

/* US 0x8001A840 */
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3) {
    s32 v = D_8008A719;

    if (mode == 1) {
        SsSeqSetDecrescendo(id, v, arg3);
#ifndef VERSION_JP
        gSndActive &= 1; /* JP does not keep these flags. */
#endif
    }
    if (mode == 0) {
        SsSeqSetCrescendo(id, v, arg3);
#ifndef VERSION_JP
        gSndActive |= 2; /* JP does not keep these flags. */
#endif
    }
}

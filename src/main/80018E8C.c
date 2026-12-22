#include "common.h"

typedef struct {
    u8 val0, val1, val2, val3;
} CdlATV;

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

void Snd_StopXa(void);
void Snd_XaPositionCallback(void);
s32 func_80031460(s32 com, u8 *param, void (*cb)(void), s32 arg3);
s32 func_800316A4(s32 arg0, CdlLOC *loc, s32 arg2, s32 arg3, s32 arg4);
s32 func_800330D0(CdlATV *vol);
CdlLOC *func_80033150(s32 i, CdlLOC *p);
extern u32 gSndActive;
extern u8 gSoundOptions[];
extern u32 gFrameCount;
extern s32 D_80091DEC;
extern s32 D_80091DF0;
extern s32 D_80092060;
extern s32 D_800922E0;
extern s32 gXaDone;
extern CdlATV D_800937C4;

/* US 0x80018E8C */
s32 Snd_UpdateXa(void) {
    CdlLOC loc;

    if (gXaDone == 0 && (gFrameCount & 0x1F) == 0) {
        if (D_80092060 > D_80091DF0 || D_80092060 < D_800922E0 - 300) {
            if (D_80091DEC != 0) {
                D_800937C4.val0 = 0;
                D_800937C4.val1 = 0;
                D_800937C4.val2 = 0;
                D_800937C4.val3 = 0;
                func_800330D0(&D_800937C4);
                D_80092060 = D_800922E0;
                func_80033150(D_800922E0, &loc);
                D_800937C4.val0 = gSoundOptions[1] * 90 / 127;
                D_800937C4.val1 = 0;
                D_800937C4.val2 = gSoundOptions[1] * 90 / 127;
                D_800937C4.val3 = 0;
                func_800330D0(&D_800937C4);
                func_800316A4(200, &loc, 0x1B, 0, -1);
            } else {
                Snd_StopXa();
                gXaDone = 1;
#ifndef VERSION_JP
                gSndActive &= 2; /* JP does not clear these flags. */
#endif
            }
        } else if (func_80031460(0x11, 0, Snd_XaPositionCallback, 0) == 0) {
            Snd_StopXa();
            gXaDone = 1;
        }
    }
    return gXaDone;
}

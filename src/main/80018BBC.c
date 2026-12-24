#include "common.h"
#include "exe.h"

void SsSeqClose(s16 arg0);
void SsVabClose(s16 arg0);

/* US 0x80018BBC */
void Snd_Unload(s32 mask) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            if (gSeqOpen[i + 1] != 0) {
                gSeqOpen[i + 1] = 0;
                SsSeqClose(gSeqIds[i + 1]);
            }
            if (gVabOpen[i + 1] != 0) {
                gVabOpen[i + 1] = 0;
                SsVabClose(D_800922D8[i + 1]);
            }
            gSndLoaded[i + 1].a = -1;
            gSndLoaded[i + 1].b = -1;
        }
    }
}

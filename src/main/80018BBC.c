#include "common.h"
#include "exe.h"

void SsSeqClose(s16 arg0);
void SsVabClose(s16 arg0);

/* US 0x80018BBC */
void Snd_Unload(s32 mask) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            if (D_8009216C[i + 1] != 0) {
                D_8009216C[i + 1] = 0;
                SsSeqClose(D_800922E8[i + 1]);
            }
            if (D_80092168[i + 1] != 0) {
                D_80092168[i + 1] = 0;
                SsVabClose(D_800922D8[i + 1]);
            }
            D_80092118[i + 1].a = -1;
            D_80092118[i + 1].b = -1;
        }
    }
}

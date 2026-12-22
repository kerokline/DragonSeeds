#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void SsUtSetReverbType(s32 arg0);
void SsUtReverbOn(void);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void SsSetMVol(s32 arg0, s32 arg1);
void SsUtSetReverbDepth(s32 arg0, s32 arg1);
extern SPair gMode;

/* US 0x80015068 */
void Mode_InitSound(void) {
    if (gMode.unk2 != 0) {
        SsUtSetReverbType(5);
        SsUtReverbOn();
        gMode.unk2 = 0;
    }
    Snd_LoadSeBank(0, 0);
    SsSetMVol(0x7F, 0x7F);
    SsUtSetReverbDepth(0x3C, 0x3C);
    *(s32 *)&gMode = 0x10002;
}

#include "common.h"
#include "exe.h"

/* US 0x80014A68 */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    /* REFACTOR(view): one store sets unk0 and unk2. */
    *(s32 *)&gFade.unk0 = arg0;
    gFade.unk4 = arg1;
    gFade.unk8 = arg2;
    gFade.unkC = arg3;
    gFade.unk6 = 1;
}

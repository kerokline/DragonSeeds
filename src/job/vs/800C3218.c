#include "common.h"

extern s32 gFxSeqFighter;
extern s16 gFxSeq[];
extern u16 gFxFrame[];
extern void (*gFxSeqFuncs[])(void);
extern void (*D_800EE0C8)(void);

/* US 0x800C3218 */
void Fx_RunSequences(void) {
    for (gFxSeqFighter = 0; gFxSeqFighter < 2; gFxSeqFighter++) {
        if (gFxSeq[gFxSeqFighter] != -1) {
            gFxFrame[gFxSeqFighter]++;
            D_800EE0C8 = gFxSeqFuncs[*(u8 *)&gFxSeq[gFxSeqFighter]];
            D_800EE0C8();
        }
    }
}

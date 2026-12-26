#include "vs.h"

/* US 0x800C3218 */
void Fx_RunSequences(void) {
    for (gFxSeqFighter = 0; gFxSeqFighter < 2; gFxSeqFighter++) {
        if (gFxSeq[gFxSeqFighter] != -1) {
            gFxFrame[gFxSeqFighter]++;
            gFxSeqFunc = gFxSeqFuncs[*(u8 *)&gFxSeq[gFxSeqFighter]];
            gFxSeqFunc();
        }
    }
}

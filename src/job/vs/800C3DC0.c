#include "vs.h"

/* US 0x800C3DC0 */
void Fx_SeqWait(void) {
    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        gFxFrame[gFxSeqFighter] = 0;
        D_800EB870[gFxSeqFighter] = 0;
        gFxAction[5][gFxSeqFighter] = 1;
    }
    if (gFxAction[5][gFxSeqFighter] == 0) {
        gFxSeq[gFxSeqFighter] = -1;
    }
}

#include "common.h"

typedef struct {
    s16 unk0[8];
    s16 unk10[2];
    s16 unk14[2];
} Struct_800EC0C8;

extern s32 gFxSeqFighter;
extern s16 gFxSeq[];
extern s16 gFxFrame[];
extern s16 D_800EB870[];
extern Struct_800EC0C8 gFxAction;

/* US 0x800C3D28 */
void Fx_SeqDefeat(void) {
    if (gFxSeq[gFxSeqFighter] & 0x8000) {
        gFxSeq[gFxSeqFighter] &= 0x7FFF;
        gFxFrame[gFxSeqFighter] = 0;
        D_800EB870[gFxSeqFighter] = 0;
        gFxAction.unk10[gFxSeqFighter] = 1;
    }
    if (gFxAction.unk10[gFxSeqFighter] == 0) {
        gFxSeq[gFxSeqFighter] = -1;
    }
}

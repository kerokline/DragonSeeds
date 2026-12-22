#include "vm.h"
/* US 0x800A8634 (JOB/VM.X) */
void Duel_ResetWager(s32 i) {
    gDuelWagers[i].unk8 = 0;
    gDuelWagers[i].unk0 = 0;
}

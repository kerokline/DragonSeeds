#include "common.h"
typedef struct { s32 a; s32 b; s32 c; s32 pad[7]; } S40;
extern S40 gDuelWagers[];
/* US 0x800A8634 (JOB/VM.X) */
void Duel_ResetWager(s32 i) {
    gDuelWagers[i].c = 0;
    gDuelWagers[i].a = 0;
}

#include "tm.h"

/* US 0x800A6154 (JOB/TM.X) */
void Trade_ResetOffer(s32 arg0) {
    gTradeOffers[arg0].state = 0;
}

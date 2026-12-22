#include "common.h"

extern s32 gTradeOffers[][9];

/* US 0x800A6154 (JOB/TM.X) */
void Trade_ResetOffer(s32 arg0) {
    gTradeOffers[arg0][0] = 0;
}

#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4[2];
    s32 unkC[2][4];
} D_800A84E8_t;

extern s32 gCardPollStep;
extern D_800A84E8_t gCardPoll;

/* US 0x800A1994 (JOB/CM.X) */
void Card_ResetPoll(void) {
    s32 i;

    gCardPollStep = 0;
    gCardPoll.unk0 = 0;
    for (i = 0; i < 2; i++) {
        gCardPoll.unk4[i] = 0;
        gCardPoll.unkC[i][0] = 0;
        gCardPoll.unkC[i][1] = 0;
        gCardPoll.unkC[i][2] = 0;
        gCardPoll.unkC[i][3] = 0;
    }
}

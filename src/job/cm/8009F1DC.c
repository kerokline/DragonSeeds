#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4[2];
    s32 unkC[2][4];
} D_800A84E8_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0[11];
} D_8008D800_t;

extern s32 gCardPollStep;
extern D_800A84E8_t gCardPoll;
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;

s32 Card_Sync(void);
void Card_Update(D_8008D800_t arg0);

/* US 0x8009F1DC (JOB/CM.X) */
void Card_PollBoth(void) {
    s32 idx;

    idx = gCardPoll.unk0;
    switch (gCardPollStep) {
    case 0:
        gCardPoll.unk4[idx] = 0;
        gCardPollStep = 1;
    case 1:
        if (Card_Sync() == -1) {
            gCardPollStep++;
        }
        break;
    case 2:
        gCardPort[idx].unk20 = 0;
        gCardPoll.unk4[0] = 0;
        gCardPoll.unk4[1] = 0;
        gCardRequest.unk0[0] = idx;
        gCardPollStep = 3;
    case 3:
        Card_Update(gCardRequest);
        if (gCardPort[idx].unk0 != 3 && gCardPort[idx].unk28 == 0) {
            gCardPoll.unk4[idx] = 1;
            gCardPoll.unkC[idx][0] = gCardPort[idx].unk0;
            gCardPoll.unkC[idx][1] = gCardPort[idx].unk4;
            gCardPoll.unkC[idx][2] = gCardPort[idx].unk18;
            if (gCardPort[idx].unk0 == 1 && gCardPort[idx].unk18 == 0) {
                gCardPoll.unkC[idx][3] = 4;
            } else if (gCardPort[idx].unk0 == 2) {
                gCardPoll.unkC[idx][3] = 2;
            } else if (gCardPort[idx].unk4 == 4) {
                gCardPoll.unkC[idx][3] = 3;
            } else {
                gCardPoll.unkC[idx][3] = 1;
            }
            gCardPoll.unk0 = (gCardPoll.unk0 + 1) & 1;
            gCardPollStep = 2;
        }
        break;
    default:
        gCardPollStep = 0;
        break;
    }
}

#include "common.h"
#include "exe.h"

s32 Card_Sync(void);
void Card_Update(CardRequest arg0);

/* US 0x80017F34: a step of a three-state sequence for one port. The early
 * exits are breaks, so they return ret through the shared return. */
s32 Card_Probe(s32 port) {
    s32 ret = 0;

    switch (D_800937B8) {
    case 0:
        if (Card_Sync() != -1) {
            break;
        }
        gCardPort[port].unk20[0] = 0;
        gCardRequest.unk0 = port;
        D_800937B8++;
        break;
    case 1:
        Card_Update(gCardRequest);
        if (gCardPort[port].unk20[0] == 0) {
            break;
        }
        D_800937B8++;
        break;
    case 2:
        Card_Update(gCardRequest);
        if (gCardPort[port].unk0 == 3) {
            break;
        }
        if (gCardPort[port].unk20[2] != 0) {
            break;
        }
        if (gCardPort[port].unk0 == 1 && gCardPort[port].unk18 == 0) {
            ret = 4;
            break;
        }
        if (gCardPort[port].unk0 == 2) {
            ret = 2;
        } else if (gCardPort[port].unk4 == 4) {
            ret = 3;
        } else {
            ret = 1;
        }
        break;
    }
    return ret;
}

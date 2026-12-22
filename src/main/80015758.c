#include "common.h"
#include "exe.h"

s32 PadGetState(s32 port);
void PadSetAct(s32 port, u8 *buf, s32 n);
s32 PadSetActAlign(s32 port, u8 *buf);

/* US 0x80015758 */
void Pad_SetupVibration(s32 port) {
    PadVibration *p;
    s32 r;

    p = &D_8008AA58[port >> 4].e[port & 3];
    r = PadGetState(port);
    if (r == 1) {
        p->b[3] = 0;
    }
    if (p->b[3] == 0) {
        PadSetAct(port, &p->b[1], 2);
        if (r == 2 || (r == 6 && PadSetActAlign(port, D_80051908) != 0)) {
            p->b[3] = 1;
        }
    }
}

#include "common.h"
#include "exe.h"

s32 DsPosToInt(sptr arg0);

/* US 0x8001B2E8 */
void Snd_XaPositionCallback(u8 arg0, sptr arg1) {
    s32 v;

    if (arg0 == 2) {
        v = DsPosToInt(arg1 + 5);
        if (v > 0) {
            gXaPosition = v;
        }
    }
}

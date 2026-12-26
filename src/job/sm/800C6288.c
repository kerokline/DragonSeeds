#include "sm.h"

/* US 0x800C6288 */
void Ending_ResetScroll(void) {
    s16 i;

    for (i = 0; i < 12; i++) {
        gEndingStripY[i] = i * 24 + 0x58;
        gEndingStripBright[i] = 0;
    }
    gEndingScroll = 0;
}

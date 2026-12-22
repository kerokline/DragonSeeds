#include "common.h"

extern s32 D_800937B8;

/* US 0x8001A6A8 */
void Card_ResetProbe(void) {
    D_800937B8 = 0;
}

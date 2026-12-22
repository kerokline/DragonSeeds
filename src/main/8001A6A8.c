#include "common.h"
#include "exe.h"

/* US 0x8001A6A8 */
void Card_ResetProbe(void) {
    D_800937B8 = 0;
}

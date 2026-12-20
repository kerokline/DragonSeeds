#include "common.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);

/* US 0x800BFDD4 */
s32 Wager_PickGear(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        switch (arg1) {
        case 0:
        case 1:
            return Rng_Range(13) * 2;
        case 2:
            return (Rng_Range(13) + 13) * 2;
        default:
            return (Rng_Range(15) + 26) * 2;
        }
    } else {
        switch (arg1) {
        case 0:
        case 1:
            return Rng_Range(8) * 2;
        case 2:
            return (Rng_Range(10) + 8) * 2;
        default:
            return (Rng_Range(12) + 18) * 2;
        }
    }
}

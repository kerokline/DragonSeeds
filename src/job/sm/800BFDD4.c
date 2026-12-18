#include "common.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);

/* US 0x800BFDD4 */
s32 func_800BFDD4(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        switch (arg1) {
        case 0:
        case 1:
            return func_800149F4(13) * 2;
        case 2:
            return (func_800149F4(13) + 13) * 2;
        default:
            return (func_800149F4(15) + 26) * 2;
        }
    } else {
        switch (arg1) {
        case 0:
        case 1:
            return func_800149F4(8) * 2;
        case 2:
            return (func_800149F4(10) + 8) * 2;
        default:
            return (func_800149F4(12) + 18) * 2;
        }
    }
}

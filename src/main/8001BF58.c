#include "common.h"

extern s16 gMode[2];

/* US 0x8001BF58 */
void func_8001BF58(void) {
    if (gMode[1] != 0) {
        gMode[1] = 0;
    }
}

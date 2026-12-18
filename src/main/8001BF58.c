#include "common.h"

extern s16 D_8008A780[2];

/* US 0x8001BF58 */
void func_8001BF58(void) {
    if (D_8008A780[1] != 0) {
        D_8008A780[1] = 0;
    }
}

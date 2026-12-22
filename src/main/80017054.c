#include "common.h"

extern u8 D_8008AA99;

/* US 0x80017054 */
u8 Lzss_IsActive(void) {
    return D_8008AA99;
}

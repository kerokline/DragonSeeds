#include "common.h"

/* US 0x80016A44 */
void func_80016A44(u8 *src, u8 *dst, u32 n) {
    u32 i;

    if (dst < src) {
        for (i = 0; i < n; i++) {
            dst[i] = src[i];
        }
    } else {
        for (i = n - 1; i >= 0; i--) {
            dst[i] = src[i];
        }
    }
}

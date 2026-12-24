#include "common.h"
#include "exe.h"

/* US 0x800170F4 */
u8 *Lzss_GetDest(void) {
    return gLzssDest;
}

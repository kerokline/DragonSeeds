#include "common.h"
#include "exe.h"

/* US 0x80017054 */
u8 Lzss_IsActive(void) {
    return gLzssWork.active;
}

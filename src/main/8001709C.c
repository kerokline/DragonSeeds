#include "common.h"
#include "exe.h"

/* US 0x8001709C */
u8 Lzss_GetChunkSize(void) {
    return gLzssWork.chunk;
}

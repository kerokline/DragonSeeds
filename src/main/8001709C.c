#include "common.h"

extern u8 D_8008AA98;

/* US 0x8001709C */
u8 Lzss_GetChunkSize(void) {
    return D_8008AA98;
}

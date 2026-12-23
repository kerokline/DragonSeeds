#include "common.h"
#include "exe.h"
u8 Lzss_SetChunkSize(u8 arg0) {
    D_8008AA98.chunk = arg0;
    return arg0;
}

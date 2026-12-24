#include "common.h"
#include "exe.h"
u8 Lzss_SetChunkSize(u8 arg0) {
    gLzssWork.chunk = arg0;
    return arg0;
}

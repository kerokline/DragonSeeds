#include "common.h"
extern u8 D_8008AA98;
u8 Lzss_SetChunkSize(u8 arg0) {
    D_8008AA98 = arg0;
    return arg0;
}

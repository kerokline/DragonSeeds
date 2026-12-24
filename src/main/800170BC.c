#include "common.h"
#include "exe.h"
void Lzss_Init(void) {
    gLzssWork.chunk = 0xFF;
    gLzssWork.active = 0;
    D_8008AA94 = 0;
    D_8008BAAD = 1;
    D_8008BAAE = 0;
}

#include "common.h"
#include "exe.h"
void Lzss_Init(void) {
    D_8008AA98.chunk = 0xFF;
    D_8008AA98.active = 0;
    D_8008AA94 = 0;
    D_8008BAAD = 1;
    D_8008BAAE = 0;
}

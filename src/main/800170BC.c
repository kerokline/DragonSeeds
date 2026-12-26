#include "common.h"
#include "exe.h"
void Lzss_Init(void) {
    gLzssWork.chunk = 0xFF;
    gLzssWork.active = 0;
    gLzssCallback = 0;
    gLzssClearPending = 1;
    gLzssClearPos = 0;
}

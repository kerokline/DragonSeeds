#include "common.h"
#include "exe.h"
s32 Lzss_GetRemaining(void) {
    s32 r = 0; if (gLzssWork.active) r = gLzssRemaining; return r;
}

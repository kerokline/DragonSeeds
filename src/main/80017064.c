#include "common.h"
extern u8 D_8008AA99;
extern s32 D_8008AA80;
s32 Lzss_GetRemaining(void) {
    s32 r = 0; if (D_8008AA99) r = D_8008AA80; return r;
}

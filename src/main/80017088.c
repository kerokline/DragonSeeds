#include "common.h"
extern s32 D_8008AA94;
s32 Lzss_SetCallback(s32 arg0) {
    s32 *p = &D_8008AA94;
    s32 old = *p;
    *p = arg0;
    return old;
}

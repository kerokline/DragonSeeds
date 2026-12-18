#include "common.h"

/* US 0x80016874: the 1-based position of pat in str, or 0. */
s32 func_80016874(u8 *str, u8 *pat) {
    u8 *p;
    u8 *a;
    u8 *b;
    s32 i;
    s32 c;

    if (*str != 0) {
        c = *pat;
        p = str;
        i = 1;
        do {
            if (*p == c) {
                a = str + i;
                for (b = pat + 1; *b != 0; b++, a++) {
                    if (*a != *b) {
                        goto next;
                    }
                }
                return i;
            }
        next:
            p++;
            i++;
        } while (*p != 0);
    }
    return 0;
}

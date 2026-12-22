#include "common.h"

/* US 0x8001B1A4 */
void Model_MoveTexRows(s32 *p) {
    s32 n;
    s32 i;
    s32 total;
    s32 len;
    s32 v;
    s32 t;
    s32 u;

    n = *p++;
    total = 0;
    for (i = 0; i < n; i++) {
        p += 5;
        total += *p;
        p += 2;
    }
    for (i = 0; i < total; i++) {
        len = ((u8 *)p)[1];
        /* REFACTOR(weight): raises len above p in global allocation */
        do {
            do {
                do {
                    do {
                        len += 1;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
        if ((*p & 0x04000000) > 0) {
            v = p[2];
            t = p[1] | 0x40000000;
            u = v;
            v &= 0xFFE0FFFF;
            v |= ((((u >> 16) & 0x1F) + 0x10) & 0x1F) << 16;
            p[1] = t;
            p[2] = v;
        }
        p += len;
    }
}

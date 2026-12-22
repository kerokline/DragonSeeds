#include "common.h"

extern s32 D_8008AA80;
extern u32 D_8008AA84;
extern u8 *D_8008AA88;
extern u8 *D_8008AA8C;
extern u8 *D_8008AA90;
extern u8 D_8008AA99;
extern s16 D_8008AA9A;
extern u8 D_8008AA9C[];
extern u8 D_8008BAAD;
extern u16 D_8008BAAE;

/* US 0x80016E48: decode the whole LZSS stream that 0x80016AE0 started.
 * The same loop as 0x80016B78, with no chunk stop and no call. */
u8 Lzss_DecodeAll(void) {
    u32 i;
    s32 *p;
    u32 flags;
    s32 remain;
    s32 r;
    u8 *src;
    u8 *dst;
    u8 *ring;
    s32 pos;
    s32 len;
    s32 k;
    u8 c;
    u8 *a;

    if (D_8008BAAD == 1) {
        p = (s32 *)D_8008AA9C;
        if (D_8008AA90 == 0) {
            for (i = D_8008BAAE; i < 0x400; i++) {
                *p++ = 0;
            }
        } else {
            for (i = D_8008BAAE; i < 0x400; i++) {
                *p++ = 0;
                if (D_8008AA90 != 0) {
                    D_8008BAAE = i;
                    goto end;
                }
            }
        }
        D_8008BAAD = 0;
        D_8008BAAE = 0;
    }
end:
    a = &D_8008AA99;
    if (*a == 0) {
        return 0;
    }
    ring = a + 3;
    flags = D_8008AA84;
    remain = D_8008AA80;
    r = D_8008AA9A;
    src = D_8008AA88;
    dst = D_8008AA8C;
    while (1) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            if (remain == 0) break;
            remain--;
            flags = *src++ | 0xFF00;
        }
        if (flags & 1) {
            if (remain == 0) break;
            c = *src++;
            *(u8 *)(r + (s32)ring) = c;
            r++;
                r &= 0xFFF;
            remain--;
            *dst++ = c;
        } else {
            if (remain == 0) break;
            remain--;
            pos = *src++;
            if (remain == 0) break;
            len = *src++;
            remain--;
            pos |= (len & 0xF0) << 4;
            len = (len & 0xF) + 2;
            for (k = 0; k <= len; k++) {
                *(u8 *)(r + (s32)ring) = *dst++ = D_8008AA9C[(pos + k) & 0xFFF];
                r++;
                r &= 0xFFF;
            }
        }
    }
    D_8008AA8C = dst;
    D_8008BAAD = 1;
    D_8008AA99 = 0;
    return 0;
}

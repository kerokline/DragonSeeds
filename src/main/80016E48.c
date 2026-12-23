#include "common.h"
#include "exe.h"

/* US 0x80016E48: decode the whole LZSS stream that 0x80016AE0 started.
 * The same loop as 0x80016B78, with no chunk stop and no call.
 * REFACTOR(order): + 4 - 4 in the ring store, as in 0x80016B78. */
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

    if (D_8008BAAD == 1) {
        p = (s32 *)D_8008AA98.ring;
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
    if (D_8008AA98.active == 0) {
        return 0;
    }
    ring = D_8008AA98.ring;
    flags = D_8008AA84;
    remain = D_8008AA80;
    r = D_8008AA98.pos;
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
            *(ring + (r + 4) - 4) = c;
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
                *(ring + (r + 4) - 4) = *dst++ = D_8008AA98.ring[(pos + k) & 0xFFF];
                r++;
                r &= 0xFFF;
            }
        }
    }
    D_8008AA8C = dst;
    D_8008BAAD = 1;
    D_8008AA98.active = 0;
    return 0;
}

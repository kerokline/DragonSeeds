#include "common.h"
#include "exe.h"

/* US 0x80016B78: decode the LZSS stream that 0x80016AE0 started, one
 * chunk at a time. It stops after each chunk when *D_8008AA90 is set, and
 * returns 1. At the end it calls D_8008AA94 and returns the active flag.
 * REFACTOR(order): + 4 - 4 in the ring store changes no value. With ring[r],
 * GCC puts the operands of the addu the other way. */
u8 Lzss_DecodeChunk(void) {
    u32 i;
    s32 *p;
    u8 stop;
    u32 flags;
    s32 remain;
    s32 r;
    s16 chunk;
    u8 *src;
    u8 *dst;
    u8 *ring;
    s32 pos;
    s32 len;
    s32 k;
    u8 c;
    u8 *act;
    void (*cb)(void);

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
                    stop = 1;
                    goto end;
                }
            }
        }
        D_8008BAAD = 0;
        D_8008BAAE = 0;
    }
    stop = 0;
end:
    if (stop == 1) {
        return D_8008AA98.active;
    }
    if (D_8008AA98.active == 0) {
        return 0;
    }
    ring = D_8008AA98.ring;
    flags = D_8008AA84;
    remain = D_8008AA80;
    r = D_8008AA98.pos;
    chunk = D_8008AA98.chunk;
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
        if (--chunk == 0) {
            if (*D_8008AA90 != 0) {
                D_8008AA84 = flags;
                D_8008AA80 = remain;
                D_8008AA98.pos = r;
                D_8008AA88 = src;
                D_8008AA8C = dst;
                return 1;
            }
            chunk = D_8008AA98.chunk;
        }
    }
    act = &D_8008AA98.active;
    *act = 0;
    cb = D_8008AA94;
    D_8008AA8C = dst;
    D_8008BAAD = 1;
    if (cb != 0) {
        cb();
    }
    return *act;
}

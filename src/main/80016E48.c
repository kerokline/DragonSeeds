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

    if (gLzssClearPending == 1) {
        p = (s32 *)gLzssWork.ring;
        if (gLzssStop == 0) {
            for (i = gLzssClearPos; i < 0x400; i++) {
                *p++ = 0;
            }
        } else {
            for (i = gLzssClearPos; i < 0x400; i++) {
                *p++ = 0;
                if (gLzssStop != 0) {
                    gLzssClearPos = i;
                    goto end;
                }
            }
        }
        gLzssClearPending = 0;
        gLzssClearPos = 0;
    }
end:
    if (gLzssWork.active == 0) {
        return 0;
    }
    ring = gLzssWork.ring;
    flags = gLzssFlags;
    remain = gLzssRemaining;
    r = gLzssWork.pos;
    src = gLzssSrc;
    dst = gLzssDest;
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
                *(ring + (r + 4) - 4) = *dst++ = gLzssWork.ring[(pos + k) & 0xFFF];
                r++;
                r &= 0xFFF;
            }
        }
    }
    gLzssDest = dst;
    gLzssClearPending = 1;
    gLzssWork.active = 0;
    return 0;
}

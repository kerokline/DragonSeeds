#include "common.h"
#include "exe.h"

u8 Lzss_DecodeAll(void);

/* US 0x80016AE0: start an LZSS decode. arg0 is the packed data, a size
 * word and then the stream. With no stop flag (arg2), it decodes all now. */
u8 Lzss_Decode(s32 *arg0, u8 *arg1, u8 *arg2) {
    u32 i;
    s32 *p;
    s32 n;

    p = (s32 *)D_8008AA98.ring;
    for (i = 0; i < 0x400; i++) {
        *p++ = 0;
    }
    D_8008AA84 = 0;
    D_8008AA98.pos = 0xFEE;
    n = *arg0;
    D_8008AA88 = (u8 *)(arg0 + 1);
    D_8008AA8C = arg1;
    D_8008AA98.active = 1;
    D_8008AA90 = arg2;
    D_8008AA80 = n;
    if (arg2 == 0) {
        Lzss_DecodeAll();
    }
    return D_8008AA98.active;
}

#include "common.h"

extern s32 D_8008AA80;
extern s32 D_8008AA84;
extern u8 *D_8008AA88;
extern u8 *D_8008AA8C;
extern u8 *D_8008AA90;
extern u8 D_8008AA99;
extern s16 D_8008AA9A;
extern s32 D_8008AA9C[];

u8 func_80016E48(void);

/* US 0x80016AE0: start an LZSS decode. arg0 is the packed data, a size
 * word and then the stream. With no stop flag (arg2), it decodes all now. */
u8 func_80016AE0(s32 *arg0, u8 *arg1, u8 *arg2) {
    u32 i;
    s32 *p;
    s32 n;

    p = D_8008AA9C;
    for (i = 0; i < 0x400; i++) {
        *p++ = 0;
    }
    D_8008AA84 = 0;
    D_8008AA9A = 0xFEE;
    n = *arg0;
    D_8008AA88 = (u8 *)(arg0 + 1);
    D_8008AA8C = arg1;
    D_8008AA99 = 1;
    D_8008AA90 = arg2;
    D_8008AA80 = n;
    if (arg2 == 0) {
        func_80016E48();
    }
    return D_8008AA99;
}

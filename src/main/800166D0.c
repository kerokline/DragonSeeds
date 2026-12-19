#include "common.h"

s32 func_8004B5B0(u8 *name, s32 mode);
s32 func_8004B5D0(s32 fd, u8 *buf, s32 n);
void func_80049C20(u8 *src, u8 *dst, s32 n);
s32 func_8004B5F0(s32 fd);

/* US 0x800166D0: read a whole file into dst, 0x8000 bytes at a time,
 * through the buffer at 0x80700000. Returns the byte count, or -1. */
s32 func_800166D0(u8 *name, u8 *dst) {
    s32 fd;
    s32 total;
    s32 n;

    fd = func_8004B5B0(name, 1);
    total = 0;
    if (fd < 0) {
    err:
        return -1;
    }
    do {
        n = func_8004B5D0(fd, (u8 *)0x80700000, 0x8000);
        total += n;
        if (n < 0) {
            goto err;
        }
        func_80049C20((u8 *)0x80700000, dst, n);
        if (n < 0x8000) {
            break;
        }
        dst += 0x8000;
    } while (1);
    func_8004B5F0(fd);
    return total;
}

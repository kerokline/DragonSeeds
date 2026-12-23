#include "common.h"
#include "ps1_addr.h"

s32 open(u8 *name, s32 mode);
s32 read(s32 fd, u8 *buf, s32 n);
void bcopy(u8 *src, u8 *dst, s32 n);
s32 close(s32 fd);

/* US 0x800166D0: read a whole file into dst, 0x8000 bytes at a time,
 * through the buffer at 0x80700000. Returns the byte count, or -1. */
s32 Host_ReadFile(u8 *name, u8 *dst) {
    s32 fd;
    s32 total;
    s32 n;

    fd = open(name, 1);
    total = 0;
    if (fd < 0) {
    err:
        return -1;
    }
    do {
        n = read(fd, PS1_ADDR(0x80700000), 0x8000);
        total += n;
        if (n < 0) {
            goto err;
        }
        bcopy(PS1_ADDR(0x80700000), dst, n);
        if (n < 0x8000) {
            break;
        }
        dst += 0x8000;
    } while (1);
    close(fd);
    return total;
}

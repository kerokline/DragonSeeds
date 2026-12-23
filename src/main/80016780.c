#include "common.h"
#include "ps1_addr.h"

s32 open(u8 *name, s32 mode);
s32 lseek(s32 fd, s32 offset, s32 whence);
s32 read(s32 fd, u8 *buf, s32 n);
void bcopy(u8 *src, u8 *dst, s32 n);
s32 close(s32 fd);

/* US 0x80016780: read count sectors from sector on, through the file
 * functions and the buffer at 0x80700000. Returns the sector count, or -1.
 * 0x80016234 holds an inlined copy of this body.
 *
 * The do-while(0) puts the barriers of the first two returns inside a
 * loop. Then the loop pass finds no barrier outside a loop, and it does
 * not move the "return -1" of the read out of the outer loop. The jump
 * pass after reload then merges the first "return -1" into that one. The
 * open test keeps a label before the seek until that pass, so the seek's
 * 0 is not replaced with the register that holds n. */
s32 Host_ReadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    s32 fd;
    s32 n;
    s32 off;
    u8 *p;

    /* REFACTOR(layout): loop notes around the entry tests keep loop.c from
     * moving the read-error return, so the label before the seek stays and
     * reload_cse keeps move a2,zero */
    do {
        if (count == 0) {
            return 0;
        }
        n = 0;
        fd = open(name, 1);
        if (fd < 0) {
            return -1;
        }
    } while (0);
    lseek(fd, sector << 11, 0);
    while (1) {
        if (read(fd, PS1_ADDR(0x80700000), 0x8000) < 0) {
            return -1;
        }
        p = PS1_ADDR(0x80700000);
        for (off = 0; off < 0x8000; off += 0x800) {
            bcopy(p, dst, 0x800);
            dst += 0x800;
            p += 0x800;
            n++;
            if (n == count) {
                goto done;
            }
        }
    }
done:
    close(fd);
    return n;
}

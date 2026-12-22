#include "common.h"

s32 Cd_StartReadSectors(u8 *name, u8 *dst, s32 sector, s32 count);
s32 func_8004B5B0(u8 *name, s32 mode);
s32 func_8004B5D0(s32 fd, u8 *buf, s32 n);
void func_80049C20(u8 *src, u8 *dst, s32 n);
s32 func_8004B5F0(s32 fd);
s32 func_8004B5C0(s32 fd, s32 offset, s32 whence);
u8 *func_80049DB0(u8 *dst, u8 *src);
/* GCC expands this memcpy inline, as lw/lh/lb when the source is aligned. */
void *memcpy(void *dst, const void *src, u32 n);
extern u8 D_80010124[];
extern u8 D_8001012C[];
extern u8 D_80010130[] __attribute__((aligned(4)));
extern u8 D_80010138[] __attribute__((aligned(4)));
extern s32 D_8005193C;
extern s32 D_80051940;

static inline s32 find(u8 *str, u8 *pat) {
    u8 *p;
    u8 *q;
    u8 *r;
    s32 i;
    s32 c;

    if (*str != 0) {
        c = *pat;
        p = str;
        i = 1;
        do {
            r = str + i;
            if (*p == c) {
                q = pat + 1;
                while (*q != 0) {
                    if (*r != *q) {
                        goto next;
                    }
                    q++;
                    r++;
                }
                return i;
            }
        next:
            p++;
            i++;
        } while (*p != 0);
    }
    return 0;
}

static inline s32 readsectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    s32 fd;
    s32 n;
    s32 off;
    u8 *p;

    if (count == 0) {
        return 0;
    }
    n = 0;
    fd = func_8004B5B0(name, 1);
    if (fd < 0) {
    err:
        return -1;
    }
    func_8004B5C0(fd, sector << 11, 0);
    while (1) {
        if (func_8004B5D0(fd, (u8 *)0x80700000, 0x8000) < 0) {
            goto err;
        }
        p = (u8 *)0x80700000;
        for (off = 0; off < 0x8000; off += 0x800) {
            func_80049C20(p, dst, 0x800);
            dst += 0x800;
            p += 0x800;
            n++;
            if (n == count) {
                goto done;
            }
        }
    }
done:
    func_8004B5F0(fd);
    return n;
}

/* US 0x80016234: read count sectors from sector on, from the CD
 * (0x800160B8) or through the file functions (the body of 0x80016780,
 * inlined). It tries again until the read does not fail. */
s32 File_StartLoadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    u8 path[128];
    s32 cd;
    s32 ret;

retry:
    if (D_8005193C == 0) {
        cd = 1;
    } else if (find(name, D_80010124) > 0) {
        cd = name[0] == 'c';
    } else {
        cd = D_80051940 & 1;
    }
    if (cd) {
        memcpy(path, D_80010130, 7);
        func_80049DB0(path, name + find(name, D_80010124));
        func_80049DB0(path, D_8001012C);
        ret = Cd_StartReadSectors(path, dst, sector, count);
    } else {
        memcpy(path, D_80010138, 5);
        func_80049DB0(path, name + find(name, D_80010124));
        ret = readsectors(path, dst, sector, count);
    }
    if (ret < 0) {
        goto retry;
    }
    return ret;
}

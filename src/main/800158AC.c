#include "common.h"
#include "exe.h"

/* One source file of the game: the file reads, from the CD and from a
 * development host. The functions are in the order of the source file, which is
 * the order on JP. On US, -O3 puts the small functions at the end, in the order
 * of their first declaration: that is the order of the prototypes below
 * (docs/exe-files.md). Do not change either order.
 *
 * -O3 puts the bodies of Str_Find, File_ReadSync, Host_ReadFile and
 * Host_ReadSectors into the functions after them that call them. */

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

CdlFILE Cd_FindTocEntry(u8 *name, s32 level, u8 **cursor);
s32 Cd_FindFile(CdlFILE *fp, u8 *path);
s32 Cd_StartReadFile(u8 *name, u8 *dst);
s32 File_StartLoad(u8 *name, u8 *dst);
s32 Cd_StartReadSectors(u8 *name, u8 *dst, s32 offset, s32 sectors);
s32 File_StartLoadSectors(u8 *name, u8 *dst, s32 sector, s32 count);
s32 Host_IsPresent(void);
s32 Cd_ReadFileNoToc(u8 *name, u8 *dest);
s32 Host_ReadFile(u8 *name, u8 *dst);
s32 Host_ReadSectors(u8 *name, u8 *dst, s32 sector, s32 count);
s32 Str_Find(u8 *str, u8 *pat);
s32 File_Load(u8 *name, u8 *dest);
s32 File_LoadSectors(u8 *name, u8 *dst, s32 sector, s32 count);
void Mem_Move(u8 *src, u8 *dst, u32 n);
s32 File_ReadSync(s32 arg0);

s32 CdControl(s32 com, void *param, u8 *result);
s32 CdControlB(s32 com, u8 *param, u8 *result);
s32 CdIntToPos(s32 i, CdlLOC *p);
s32 CdPosToInt(CdlLOC *p);
s32 CdRead(s32 sectors, u8 *buf, s32 mode);
s32 CdReadSync(s32 mode, u8 *result);
s32 CdSearchFile(CdlFILE *fp, u8 *name);
s32 CdSync(s32 mode, u8 *result);
void VSync(s32 arg0);
void bcopy(u8 *src, u8 *dst, s32 n);
s32 close(s32 fd);
s32 lseek(s32 fd, s32 offset, s32 whence);
/* GCC expands this memcpy inline, as lw/lh/lb when the source is aligned. */
void *memcpy(void *dst, const void *src, u32 n);
s32 open(u8 *name, s32 mode);
s32 read(s32 fd, u8 *buf, s32 n);
u8 *strcat(u8 *dst, u8 *src);
s32 strcmp(u8 *a, u8 *b);
u8 *strcpy(u8 *dst, u8 *src);

/* US 0x80016874: the 1-based position of pat in str, or 0. */
s32 Str_Find(u8 *str, u8 *pat) {
    u8 *p;
    u8 *a;
    u8 *b;
    s32 i;
    s32 c;

    if (*str != 0) {
        c = *pat;
        p = str;
        i = 1;
        do {
            if (*p == c) {
                a = str + i;
                for (b = pat + 1; *b != 0; b++, a++) {
                    if (*a != *b) {
                        goto next;
                    }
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

/* US 0x800165A0 */
s32 Host_IsPresent(void) {
    s32 fd;
    s32 ok;

    if (gHostPresent == -1) {
        fd = open(gHostProbeFile, 1);
        if (fd >= 0) {
            close(fd);
            ok = 1;
        } else {
            ok = 0;
        }
        gHostPresent = ok;
    }
    return gHostPresent;
}

/* US 0x800158AC: find the entry for name at a level in a list of directory
 * records. cursor points at the next record. A record holds the level, the
 * position bytes in reverse order, the size and the name. Two return
 * statements put a label before the move to v0, so the move stays after
 * the struct copy. The copy of the name has more steps than it needs. With
 * fewer, -O3 puts this body into Cd_FindFile, and retail does not. The source
 * form is not known. */
CdlFILE Cd_FindTocEntry(u8 *name, s32 level, u8 **cursor) {
    u8 buf[16];
    CdlFILE f;
    u8 *p;
    u8 *q;
    u8 *d;
    u8 *s;
    s32 c;

    p = *cursor;
loop:
    q = p;
    if (*p == 0) {
        f.pos.track = 0;
        f.pos.minute = f.pos.second = f.pos.sector = 0xFF;
        f.size = 0;
        return f;
    }
    d = buf;
    s = p;
    s += 8;
    for (; *s >= 0x20; s++) {
        c = *s;
        *d++ = c;
    }
    *d = 0;
    p = s;
    if (*q != level) {
        goto loop;
    }
    if (strcmp(name, buf) != 0) {
        goto loop;
    }
    q++;
    f.pos.track = 1;
    f.pos.sector = *q++;
    f.pos.second = *q++;
    f.pos.minute = *q++;
    f.size = *q++;
    f.size += *q++ << 8;
    f.size += *q++ << 16;
    f.size += *q++ << 24;
    strcpy(f.name, buf);
    *cursor = p;
    return f;
}

/* US 0x80015A44 */
s32 Cd_FindFile(CdlFILE *fp, u8 *path) {
    u8 dirs[16][16];
#ifdef VERSION_JP
    /* JP: an 8-byte local, in memory from its declaration, so its stack
     * slot comes before f. */
    u8 *arg[2];
#define ARG arg[0]
#define ARG_PTR arg
#endif
#ifndef VERSION_JP
    u8 *arg;
#define ARG arg
#define ARG_PTR &arg
#endif
    s32 n;
    s32 i;
    u8 c;

    n = 0;
    while (*path >= 0x20) {
        if (*path == ';') {
            break;
        }
        if (*path == '\\') {
            i = 0;
            do {
                c = *++path;
                if (c == 0x5C || c < 0x20 || c == 0x3B) {
                    dirs[n][i] = 0;
                    if (dirs[n][i - 1] == 0x2E) {
                        dirs[n][i - 1] = 0;
                    }
                    break;
                }
                dirs[n][i] = c;
                i++;
            } while (1);
        }
        n++;
    }
    ARG = gCdFileTablePtr;
    for (i = 0; i < n; i++) {
        *fp = Cd_FindTocEntry(dirs[i], i + 1, ARG_PTR);
        if (fp->pos.track == 0) {
            return 0;
        }
    }
    CdIntToPos(CdPosToInt(&fp->pos) + 150, &fp->pos);
    return 1;
}

/* US 0x80016A98 */
s32 File_ReadSync(s32 arg0) {
    s32 ret;

    if (gCdReadPending != 0) {
        ret = CdReadSync(arg0, 0);
        if (ret == 0) {
            gCdReadPending = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}

/* US 0x80015BD8 */
s32 Cd_StartReadFile(u8 *name, u8 *dst) {
    u8 path[128];
    CdlFILE fp;
    s32 sectors;

    path[0] = '\\';
    strcpy(&path[1], name + Str_Find(name, gDeviceSeparator));
    if (Str_Find(path, gCdVersionMark) == 0) {
        strcat(path, gCdVersionSuffix);
    }
retry1:
    if (CdControlB(0xE, gCdReadMode, 0) == 0) {
        goto retry1;
    }
    if (Cd_FindFile(&fp, path) == 0) {
        return -2;
    }
    sectors = (fp.size + 0x7FF) >> 11;
retry2:
    if (CdControl(0x15, &fp, 0) == 0) {
        goto retry2;
    }
    if (CdRead(sectors, dst, 0x80) == 0) {
        return -4;
    }
    gCdReadPending = 1;
    return fp.size;
}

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

/* US 0x80015DB8: load a file to dst, from the CD (0x80015BD8) or through
 * the file functions (0x800166D0). */
s32 File_StartLoad(u8 *name, u8 *dst) {
    u8 path[128];
    s32 cd;

    if (gHostPresent == 0) {
        cd = 1;
    } else if (Str_Find(name, gDeviceSeparator) > 0) {
        cd = name[0] == 'c';
    } else {
        cd = gLoadFromCd & 1;
    }
    if (cd) {
        memcpy(path, gCdDeviceName, 7);
        strcat(path, name + Str_Find(name, gDeviceSeparator));
        strcat(path, gCdVersionSuffix);
        return Cd_StartReadFile(path, dst);
    }
    memcpy(path, gHostDeviceName, 5);
    strcat(path, name + Str_Find(name, gDeviceSeparator));
    return Host_ReadFile(path, dst);
}

/* US 0x800168F4 */
s32 File_Load(u8 *name, u8 *dest) {
    s32 r;
    s32 e;

retry:
    if (CdSync(0, 0) != 2) {
        goto retry;
    }
    r = File_StartLoad(name, dest);
    if (r < 0) {
        goto retry;
    }
    e = File_ReadSync(0);
    if (e != 0) {
        goto retry;
    }
    return r;
}

/* US 0x800160B8 */
s32 Cd_StartReadSectors(u8 *name, u8 *dst, s32 offset, s32 sectors) {
    u8 path[128];
    CdlFILE fp;

    if (sectors == 0) {
        return 0;
    }
    path[0] = '\\';
    strcpy(&path[1], name + Str_Find(name, gDeviceSeparator));
    strcat(path, gCdVersionSuffix);
    if (CdControlB(0xE, gCdReadMode, 0) == 0) {
        return -1;
    }
    if (Cd_FindFile(&fp, path) == 0) {
        return -1;
    }
    CdIntToPos(CdPosToInt(&fp.pos) + offset, &fp.pos);
    if (CdControl(0x15, &fp, 0) == 0) {
        return -1;
    }
    if (CdRead(sectors, dst, 0x80) == 0) {
        return -1;
    }
    gCdReadPending = 1;
    return fp.size;
}

/* US 0x80016780: read count sectors from sector on, through the file
 * functions and the buffer at 0x80700000. Returns the sector count, or -1.
 */
s32 Host_ReadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    s32 fd;
    s32 n;
    s32 off;
    u8 *p;

    if (count == 0) {
        return 0;
    }
    n = 0;
    fd = open(name, 1);
    if (fd < 0) {
        return -1;
    }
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
                close(fd);
                return n;
            }
        }
    }
}

/* US 0x80016234: read count sectors from sector on, from the CD
 * (0x800160B8) or through the file functions (0x80016780). It tries
 * again until the read does not fail. */
s32 File_StartLoadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    u8 path[128];
    s32 cd;
    s32 ret;

retry:
    if (gHostPresent == 0) {
        cd = 1;
    } else if (Str_Find(name, gDeviceSeparator) > 0) {
        cd = name[0] == 'c';
    } else {
        cd = gLoadFromCd & 1;
    }
    if (cd) {
        memcpy(path, gCdDeviceName, 7);
        strcat(path, name + Str_Find(name, gDeviceSeparator));
        strcat(path, gCdVersionSuffix);
        ret = Cd_StartReadSectors(path, dst, sector, count);
    } else {
        memcpy(path, gHostDeviceName, 5);
        strcat(path, name + Str_Find(name, gDeviceSeparator));
        ret = Host_ReadSectors(path, dst, sector, count);
    }
    if (ret < 0) {
        goto retry;
    }
    return ret;
}

/* US 0x80016998 */
s32 File_LoadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    s32 r;
    s32 e;

retry:
    r = File_StartLoadSectors(name, dst, sector, count);
    if (r < 0) {
        goto retry;
    }
    e = File_ReadSync(0);
    if (e != 0) {
        goto retry;
    }
    return r;
}

/* US 0x800165FC */
s32 Cd_ReadFileNoToc(u8 *name, u8 *dest) {
    u8 path[0x80];
    CdlFILE fp;
    s32 n;

    path[0] = '\\';
    strcpy(path + 1, name);
    strcat(path, gCdVersionSuffix);
retry:
    if (CdControlB(0xE, gCdReadMode, 0) == 0) {
        goto retry;
    }
    VSync(3);
    if (CdSearchFile(&fp, path) == 0) {
        goto retry;
    }
    n = (fp.size + 0x7FF) >> 11;
    if (CdControl(2, &fp, 0) == 0) {
        goto retry;
    }
    if (CdRead(n, dest, 0x80) == 0) {
        goto retry;
    }
    if (CdReadSync(0, 0) != 0) {
        goto retry;
    }
    return fp.size;
}

/* US 0x80016A44 */
void Mem_Move(u8 *src, u8 *dst, u32 n) {
    u32 i;

    if (dst < src) {
        for (i = 0; i < n; i++) {
            dst[i] = src[i];
        }
    } else {
        for (i = n - 1; i >= 0; i--) {
            dst[i] = src[i];
        }
    }
}

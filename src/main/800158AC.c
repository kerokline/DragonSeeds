#include "common.h"

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

s32 func_80049E60(u8 *a, u8 *b);
u8 *func_80049ED0(u8 *dst, u8 *src);

/* US 0x800158AC: find the entry for name at a level in a list of directory
 * records. cursor points at the next record. A record holds the level, the
 * position bytes in reverse order, the size and the name. Two return
 * statements put a label before the move to v0, so the move stays after
 * the struct copy. */
CdlFILE Cd_FindTocEntry(u8 *name, s32 level, u8 **cursor) {
    u8 buf[16];
    CdlFILE f;
    u8 *p;
    u8 *q;
    u8 *d;
    u8 *s;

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
    for (s = p + 8; *s >= 0x20; s++) {
        *d++ = *s;
    }
    *d = 0;
    p = s;
    if (*q != level) {
        goto loop;
    }
    if (func_80049E60(name, buf) != 0) {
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
    func_80049ED0(f.name, buf);
    *cursor = p;
    return f;
}

#include "common.h"

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

s32 func_80015A44(CdlFILE *fp, u8 *name);
s32 func_8002CBEC(s32 com, CdlFILE *param, u8 *result);
s32 func_8002CE5C(s32 com, u8 *param, u8 *result);
s32 func_8002D04C(s32 i, CdlLOC *p);
s32 func_8002D150(CdlLOC *p);
s32 func_8002F860(s32 sectors, u32 *buf, s32 mode);
u8 *func_80049DB0(u8 *dst, u8 *src);
u8 *func_80049ED0(u8 *dst, u8 *src);
extern u8 D_80010124[];
extern u8 D_8001012C[];
extern s32 D_80051944;
extern u8 D_80051948[];

/* US 0x800160B8 */
s32 func_800160B8(u8 *name, u32 *dst, s32 offset, s32 sectors) {
    u8 path[128];
    CdlFILE fp;
    u8 *p;
    u8 *q;
    u8 *r;
    s32 i;
    s32 idx;
    u8 *pat;
    s32 c;

    if (sectors == 0) {
        return 0;
    }
    pat = D_80010124;
    path[0] = '\\';
    if (*name != 0) {
        c = *pat;
        p = name;
        i = 1;
        do {
            r = name + i;
            if (*p == c) {
                q = pat + 1;
                while (*q != 0) {
                    if (*r != *q) {
                        goto next;
                    }
                    q++;
                    r++;
                }
                idx = i;
                goto done;
            }
        next:
            p++;
            i++;
        } while (*p != 0);
    }
    idx = 0;
done:
    func_80049ED0(&path[1], name + idx);
    func_80049DB0(path, D_8001012C);
    if (func_8002CE5C(0xE, D_80051948, 0) == 0) {
        return -1;
    }
    if (func_80015A44(&fp, path) == 0) {
        return -1;
    }
    func_8002D04C(func_8002D150(&fp.pos) + offset, &fp.pos);
    if (func_8002CBEC(0x15, &fp, 0) == 0) {
        return -1;
    }
    if (func_8002F860(sectors, dst, 0x80) == 0) {
        return -1;
    }
    D_80051944 = 1;
    return fp.size;
}

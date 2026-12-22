#include "common.h"

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

s32 Cd_FindFile(CdlFILE *fp, u8 *name);
s32 func_8002CBEC(s32 com, CdlFILE *param, u8 *result);
s32 func_8002CE5C(s32 com, u8 *param, u8 *result);
s32 func_8002F860(s32 sectors, u32 *buf, s32 mode);
u8 *func_80049DB0(u8 *dst, u8 *src);
u8 *func_80049ED0(u8 *dst, u8 *src);
extern u8 D_80010124[];
extern u8 D_80010128[];
extern u8 D_8001012C[];
extern s32 gCdReadPending;
extern u8 D_80051948[];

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

/* US 0x80015BD8 */
s32 Cd_StartReadFile(u8 *name, u32 *dst) {
    u8 path[128];
    CdlFILE fp;
    s32 sectors;

    path[0] = '\\';
    func_80049ED0(&path[1], name + find(name, D_80010124));
    if (find(path, D_80010128) == 0) {
        func_80049DB0(path, D_8001012C);
    }
retry1:
    if (func_8002CE5C(0xE, D_80051948, 0) == 0) {
        goto retry1;
    }
    if (Cd_FindFile(&fp, path) == 0) {
        return -2;
    }
    sectors = (fp.size + 0x7FF) >> 11;
retry2:
    if (func_8002CBEC(0x15, &fp, 0) == 0) {
        goto retry2;
    }
    if (func_8002F860(sectors, dst, 0x80) == 0) {
        return -4;
    }
    gCdReadPending = 1;
    return fp.size;
}

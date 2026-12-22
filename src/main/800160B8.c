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
s32 CdControl(s32 com, CdlFILE *param, u8 *result);
s32 CdControlB(s32 com, u8 *param, u8 *result);
s32 CdIntToPos(s32 i, CdlLOC *p);
s32 CdPosToInt(CdlLOC *p);
s32 CdRead(s32 sectors, u32 *buf, s32 mode);
u8 *strcat(u8 *dst, u8 *src);
u8 *strcpy(u8 *dst, u8 *src);
extern u8 D_80010124[];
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

/* US 0x800160B8 */
s32 Cd_StartReadSectors(u8 *name, u32 *dst, s32 offset, s32 sectors) {
    u8 path[128];
    CdlFILE fp;

    if (sectors == 0) {
        return 0;
    }
    path[0] = '\\';
    strcpy(&path[1], name + find(name, D_80010124));
    strcat(path, D_8001012C);
    if (CdControlB(0xE, D_80051948, 0) == 0) {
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

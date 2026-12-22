#include "common.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

void strcpy(char *dst, char *src);
void strcat(char *dst, char *src);
s32 CdControlB(s32 com, u8 *param, u8 *result);
void VSync(s32 arg0);
s32 CdSearchFile(CdlFILE *fp, char *name);
s32 CdControl(s32 com, u8 *param, u8 *result);
s32 CdRead(s32 sectors, u8 *buf, s32 mode);
s32 CdReadSync(s32 mode, u8 *result);
extern char D_8001012C[];
extern u8 D_80051948[];

/* US 0x800165FC */
s32 Cd_ReadFileNoToc(char *name, u8 *dest) {
    char path[0x80];
    CdlFILE fp;
    s32 n;

    path[0] = '\\';
    strcpy(path + 1, name);
    strcat(path, D_8001012C);
retry:
    if (CdControlB(0xE, D_80051948, 0) == 0) {
        goto retry;
    }
    VSync(3);
    if (CdSearchFile(&fp, path) == 0) {
        goto retry;
    }
    n = (fp.size + 0x7FF) >> 11;
    if (CdControl(2, (u8 *)&fp, 0) == 0) {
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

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

void func_80049ED0(char *dst, char *src);
void func_80049DB0(char *dst, char *src);
s32 func_8002CE5C(s32 com, u8 *param, u8 *result);
void func_8002BD50(s32 arg0);
s32 func_8002E930(CdlFILE *fp, char *name);
s32 func_8002CBEC(s32 com, u8 *param, u8 *result);
s32 func_8002F860(s32 sectors, u8 *buf, s32 mode);
s32 func_8002F960(s32 mode, u8 *result);
extern char D_8001012C[];
extern u8 D_80051948[];

/* US 0x800165FC */
s32 Cd_ReadFileNoToc(char *name, u8 *dest) {
    char path[0x80];
    CdlFILE fp;
    s32 n;

    path[0] = '\\';
    func_80049ED0(path + 1, name);
    func_80049DB0(path, D_8001012C);
retry:
    if (func_8002CE5C(0xE, D_80051948, 0) == 0) {
        goto retry;
    }
    func_8002BD50(3);
    if (func_8002E930(&fp, path) == 0) {
        goto retry;
    }
    n = (fp.size + 0x7FF) >> 11;
    if (func_8002CBEC(2, (u8 *)&fp, 0) == 0) {
        goto retry;
    }
    if (func_8002F860(n, dest, 0x80) == 0) {
        goto retry;
    }
    if (func_8002F960(0, 0) != 0) {
        goto retry;
    }
    return fp.size;
}

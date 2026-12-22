#include "common.h"

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    u8 name[16];
} CdlFILE;

void Cd_FindTocEntry(CdlFILE *fp, u8 *name, s32 level, s32 *arg3);
s32 func_8002D04C(s32 i, CdlLOC *p);
s32 func_8002D150(CdlLOC *p);
extern s32 D_8008AA78;

/* US 0x80015A44 */
s32 Cd_FindFile(CdlFILE *fp, u8 *path) {
    u8 dirs[16][16];
#ifdef VERSION_JP
    /* JP: an 8-byte local, in memory from its declaration, so its stack
     * slot comes before f. */
    s32 arg[2];
#define ARG arg[0]
#define ARG_PTR arg
#endif
    CdlFILE f;
#ifndef VERSION_JP
    s32 arg;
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
    ARG = D_8008AA78;
    for (i = 0; i < n; i++) {
        Cd_FindTocEntry(&f, dirs[i], i + 1, ARG_PTR);
        *fp = f;
        if (fp->pos.track == 0) {
            return 0;
        }
    }
    func_8002D04C(func_8002D150(&fp->pos) + 150, &fp->pos);
    return 1;
}

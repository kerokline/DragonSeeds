#include "common.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

extern u8 *D_800C9334;
extern POLY_FT4 *D_800CB800[];
extern POLY_FT4 *D_800CB810[];

/* US 0x800B05DC */
void func_800B05DC(s32 arg0) {
    s32 i;
    s32 j;
    POLY_FT4 *p;

#ifdef VERSION_JP
    *(D_800CB800 + arg0 * 2) = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 32 * sizeof(POLY_FT4);
    *(D_800CB800 + arg0 * 2 + 1) = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 32 * sizeof(POLY_FT4);
    *(D_800CB810 + arg0 * 2) = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 4 * sizeof(POLY_FT4);
    *(D_800CB810 + arg0 * 2 + 1) = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 4 * sizeof(POLY_FT4);
#else
    D_800CB800[arg0 * 2] = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 32 * sizeof(POLY_FT4);
    D_800CB800[arg0 * 2 + 1] = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 32 * sizeof(POLY_FT4);
    D_800CB810[arg0 * 2] = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 4 * sizeof(POLY_FT4);
    D_800CB810[arg0 * 2 + 1] = (POLY_FT4 *)D_800C9334;
    D_800C9334 += 4 * sizeof(POLY_FT4);
#endif

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            p = &D_800CB800[arg0 * 2 + i][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        for (j = 0; j < 4; j++) {
            p = &D_800CB810[arg0 * 2 + i][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
    }
}

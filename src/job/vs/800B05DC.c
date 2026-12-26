#include "vs.h"

/* US 0x800B05DC */
void Fx_InitShotStorm9(s32 arg0) {
    s32 i;
    s32 j;
    POLY_FT4 *p;

    gShotStormPrims[arg0 * 2] = (POLY_FT4 *)gFxPrimAlloc;
    gFxPrimAlloc += 32 * sizeof(POLY_FT4);
    gShotStormPrims[arg0 * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
    gFxPrimAlloc += 32 * sizeof(POLY_FT4);
    gShot9PuffPrims[arg0 * 2] = (POLY_FT4 *)gFxPrimAlloc;
    gFxPrimAlloc += 4 * sizeof(POLY_FT4);
    gShot9PuffPrims[arg0 * 2 + 1] = (POLY_FT4 *)gFxPrimAlloc;
    gFxPrimAlloc += 4 * sizeof(POLY_FT4);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            p = &gShotStormPrims[arg0 * 2 + i][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        for (j = 0; j < 4; j++) {
            p = &gShot9PuffPrims[arg0 * 2 + i][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
    }
}

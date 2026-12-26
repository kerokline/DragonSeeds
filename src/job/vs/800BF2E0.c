#include "vs.h"

/* A PsyQ POLY_GT4 (libgpu.h layout). */
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
void SetSemiTrans(void *p, s32 abe);
void SetPolyFT4(POLY_FT4 *p);
void SetPolyGT4(POLY_GT4 *p);

/* US 0x800BF2E0 */
void Battle_InitArenaPolys(void) {
    s32 i;
    s32 j;
    s32 k;
    u16 tpage;
    u16 clut;
    u16 clut2;
    POLY_GT4 *g;
    POLY_FT4 *p;

    tpage = GetTPage(0, 0, 0x1C0, 0x100);
    clut = GetClut(0x1C0, 0x1F1);
    clut2 = GetClut(0x1C0, 0x1F2);
    for (j = 0; j < 2; j++) {
        g = gArenaFloorPrims[j];
        for (k = 0; k < 220; k++) {
            SetPolyGT4(g);
            g->clut = clut;
            g->tpage = tpage;
            g->u0 = 0;
            g->v0 = 0;
            g->u1 = 0x3F;
            g->v1 = 0;
            g->u2 = 0;
            g->v2 = 0x3F;
            g->u3 = 0x3F;
            g->v3 = 0x3F;
            SetSemiTrans(g, 0);
            g++;
            SetPolyGT4(g);
            g->u0 = 0x40;
            g->u1 = 0x7F;
            g->u2 = 0x40;
            g->clut = clut2;
            g->tpage = tpage;
            g->v0 = 0;
            g->v1 = 0;
            g->v2 = 0x3F;
            g->u3 = 0x7F;
            g->v3 = 0x3F;
            SetSemiTrans(g, 0);
            g++;
        }
    }
    clut = GetClut(0x300, 0xF1);
    for (i = 0; i < 2; i++) {
        tpage = GetTPage(1, 0, 0x300, 0);
        p = gArenaBackPrims[i];
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 2; j++) {
                SetPolyFT4(p);
                p->clut = clut;
                p->tpage = tpage;
                SetSemiTrans(p, 0);
                p += 2;
            }
            tpage = GetTPage(1, 0, 0x380, 0);
            p = gArenaBackPrims[i];
            p++;
        }
    }
    switch (gArenaId) {
    case 1:
        for (i = 0; i < 2; i++) {
            p = gArenaNearPrims[i];
            tpage = GetTPage(0, 0, 0x1C0, 0x100);
            clut = GetClut(0x1C0, 0x1F5);
            for (k = 0; k < 2; k++) {
                for (j = 0; j < 2; j++) {
                    SetPolyFT4(p);
                    p->clut = clut;
                    p->tpage = tpage;
                    SetSemiTrans(p, 0);
                    p += 2;
                }
                tpage = GetTPage(0, 0, 0x200, 0x100);
                p = gArenaNearPrims[i];
                p++;
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            tpage = GetTPage(0, 0, 0x240, 0x100);
            p = gArenaNearPrims[i];
            clut = GetClut(0x1C0, 0x1F9);
            for (k = 0; k < 2; k++) {
                for (j = 0; j < 2; j++) {
                    SetPolyFT4(p);
                    p->clut = clut;
                    p->tpage = tpage;
                    SetSemiTrans(p, 0);
                    p += 2;
                }
                tpage = GetTPage(0, 0, 0x280, 0x100);
                p = gArenaNearPrims[i];
                p++;
            }
            p = gArenaNearPrims[i];
            p += 4;
            tpage = GetTPage(0, 0, 0x240, 0x100);
            clut = GetClut(0x1C0, 0x1F8);
            for (j = 0; j < 2; j++) {
                SetPolyFT4(p);
                p->clut = clut;
                p->tpage = tpage;
                SetSemiTrans(p, 0);
                p++;
                tpage = GetTPage(0, 0, 0x280, 0x100);
            }
        }
        break;
    }
}

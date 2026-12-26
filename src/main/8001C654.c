#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);

/* JP 0x8001B2A4 draws five items, not seven, at another place, and reads
 * other buttons. */
#ifdef VERSION_JP
#define C654_X0 -12
#define C654_ITEMS 5
#define C654_CURSOR 2
#else
#define C654_X0 -40
#define C654_ITEMS 7
#define C654_CURSOR 3
#endif

/* US 0x8001C654 */
void OptMenu_Surrender(void) {
    s32 i;
    s32 j;

    if (gOptMenu.s.flags < 0) {
        gOptMenu.s.flags &= 0x7FFFFFFF;
        gOptMenu.s.cursor = 1;
    }
    Tex_SetSprite(gOptMenuTex, &gSprites[0], 0, 0);
    gSprites[0].x = C654_X0;
    gSprites[0].y = -56;
    gSprites[0].w = 24;
    gSprites[0].h = 16;
    gSprites[0].u = 0xD0;
    gSprites[0].v = 16;
    gSprites[0].cy++;
    if (gOptMenu.s.sel != 0) {
        gSprites[0].u = 0xE8;
    }
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    for (i = 0, j = 1; i < C654_ITEMS; i++, j++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[j], 0, 0);
        gSprites[j].x = gOptSurrenderRects[i].x;
        gSprites[j].y = gOptSurrenderRects[i].y;
        gSprites[j].w = gOptSurrenderRects[i].w;
        gSprites[j].h = gOptSurrenderRects[i].h;
        gSprites[j].u = gOptSurrenderRects[i].u;
        gSprites[j].v = gOptSurrenderRects[i].v;
#ifndef VERSION_JP
        if (i >= 4) {
            gSprites[j].cy += 2;
        }
#endif
        GsSortFastSprite(&gSprites[j], &gOt0[gActiveBuffer], 2);
    }
    gSprites[gOptMenu.s.cursor + C654_CURSOR].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.s.cursor + C654_CURSOR], &gOt0[gActiveBuffer], 1);
    if (gOptMenuPad & ((0x1000 << gOptMenu.s.sel) | (0x4000 << gOptMenu.s.sel))) {
        Snd_PlaySe(0);
        gOptMenu.s.cursor ^= 1;
    }
#ifdef VERSION_JP
    if (gOptMenuPad & (0x20 << gOptMenu.s.sel)) {
        if (gOptMenu.s.cursor == 0) {
            gOptMenuResult = 2;
            if (gOptMenu.s.sel > 0) {
                gOptMenuResult = 3;
            }
        } else {
            gOptMenu.s.flags = 0x80000000;
            Snd_PlaySe(4);
        }
    }
    if (gOptMenuPad & (0x800 << gOptMenu.s.sel)) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
    if (gOptMenuPad & (0x40 << gOptMenu.s.sel)) {
        Snd_PlaySe(4);
        gOptMenu.s.flags = 0x80000000;
    }
#else
    if (gOptMenuPad & (0x40 << gOptMenu.s.sel)) {
        Snd_PlaySe(1);
        if (gOptMenu.s.cursor == 0) {
            gOptMenuResult = 2;
            if (gOptMenu.s.sel > 0) {
                gOptMenuResult = 3;
            }
        } else {
            gOptMenuResult = 1;
        }
    }
    if (gOptMenuPad & (0x10 << gOptMenu.s.sel)) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
#endif
}

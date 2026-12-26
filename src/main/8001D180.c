#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);

/* US 0x8001D180 */
void OptMenu_KeyPickPlayer(void) {
    s32 i;

    if (gOptMenu.s.flags < 0) {
        gOptMenu.s.flags &= 0x7FFFFFFF;
        gOptMenu.s.cursor = 0;
    }
    for (i = 0; i < 8; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptKeyPickRects[i].x;
        gSprites[i].y = gOptKeyPickRects[i].y;
        gSprites[i].w = gOptKeyPickRects[i].w;
        gSprites[i].h = gOptKeyPickRects[i].h;
        gSprites[i].u = gOptKeyPickRects[i].u;
        gSprites[i].v = gOptKeyPickRects[i].v;
        if (i < 2) {
            gSprites[i].cy++;
        }
        if (i >= 5) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 2);
    }
    gSprites[gOptMenu.s.cursor + 2].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.s.cursor + 2], &gOt0[gActiveBuffer], 1);
    if (gOptMenuPad & 0x400040) {
        Snd_PlaySe(1);
        switch (gOptMenu.s.cursor) {
        case 0:
        case 1:
            gOptMenu.s.sel = gOptMenu.s.cursor;
            gOptMenu.s.flags = 0x80000004;
            break;
        case 2:
            gOptMenuResult = 1;
            break;
        }
    }
    if (gOptMenuPad & 0x10001000) {
        gOptMenu.s.cursor--;
        Snd_PlaySe(0);
        if (gOptMenu.s.cursor < 0) {
            gOptMenu.s.cursor = 2;
        }
    }
    if (gOptMenuPad & 0x40004000) {
        gOptMenu.s.cursor++;
        Snd_PlaySe(0);
        if (gOptMenu.s.cursor >= 3) {
            gOptMenu.s.cursor = 0;
        }
    }
    if (gOptMenuPad & 0x100010) {
        gOptMenu.s.flags = 0x80000000;
        Snd_PlaySe(4);
    }
}

#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);

/* US 0x8001D454 */
void OptMenu_KeyConfig(void) {
    s32 i;
    s32 sel;
    u32 v;
    s32 m;

    if (gOptMenu.s.flags < 0) {
        gOptMenu.s.flags &= 0x7FFFFFFF;
        gOptMenu.s.mode = 0;
    }
    sel = gOptMenu.s.sel;
    for (i = 0; i < 9; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptKeyRects[i].x;
        gSprites[i].y = gOptKeyRects[i].y;
        gSprites[i].w = gOptKeyRects[i].w;
        gSprites[i].h = gOptKeyRects[i].h;
        gSprites[i].u = gOptKeyRects[i].u;
        gSprites[i].v = gOptKeyRects[i].v;
        if (i < 2) {
            gSprites[i].cy++;
        }
        if (i >= 6) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 2);
    }
    Tex_SetSprite(gOptMenuTex, &gSprites[0], 0, 0);
    gSprites[0].x = gOptKeyPlayerRects[sel].x;
    gSprites[0].y = gOptKeyPlayerRects[sel].y;
    gSprites[0].w = gOptKeyPlayerRects[sel].w;
    gSprites[0].h = gOptKeyPlayerRects[sel].h;
    gSprites[0].u = gOptKeyPlayerRects[sel].u;
    gSprites[0].v = gOptKeyPlayerRects[sel].v;
    gSprites[0].cy++;
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    Tex_SetSprite(gOptMenuTex, &gSprites[0], 0, 0);
    gSprites[0].x = -24;
    gSprites[0].y = -41;
    gSprites[0].w = 16;
    gSprites[0].h = 16;
    gSprites[0].u = gOptions.unk4[sel] << 4;
    gSprites[0].v = 0xE0;
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    if (gOptMenuPad & 0x50005000) {
        Snd_PlaySe(0);
        gOptMenu.s.mode ^= 1;
    }
    m = gOptMenu.s.mode;
    switch (m) {
    case 0:
        gSprites[0].cy += 1;
        gSprites[2].cy += 1;
        gSprites[3].cy += 1;
        gSprites[4].cy += 1;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[2], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[4], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0x80008000) {
            Snd_PlaySe(1);
            gOptions.unk4[sel] = (gOptions.unk4[sel] - 1) & 3;
        }
        if (gOptMenuPad & 0x20002000) {
            Snd_PlaySe(1);
            gOptions.unk4[sel] = (gOptions.unk4[sel] + 1) & 3;
        }
        break;
    case 1:
        gSprites[5].cy += 1;
        GsSortFastSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = m;
        }
        break;
    }
    i = gOptions.unk4[sel] >= 2;
    v = gOptions.unk4[sel] & 1;
    Tex_SetSprite(gOptMenuKeyTex + i, &gSprites[0], 0, 0);
    gSprites[0].x = gOptKeyLayoutRects[v].x;
    gSprites[0].y = gOptKeyLayoutRects[v].y;
    gSprites[0].w = gOptKeyLayoutRects[v].w;
    gSprites[0].h = gOptKeyLayoutRects[v].h;
    gSprites[0].u += gOptKeyLayoutRects[v].u;
    gSprites[0].v += gOptKeyLayoutRects[v].v;
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    if (gOptMenuPad & 0x100010) {
        Snd_PlaySe(4);
        if (gOptMenuKind == 1) {
            gOptMenu.s.flags = 3;
        } else {
            gOptMenu.s.flags = 0x80000000;
        }
    }
}

#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);

#ifdef VERSION_JP
/* JP 0x8001AF44: a different main menu. It has 3 items (2 when
   gOptMenuKind < 3), other flag values and other buttons. */
void OptMenu_Main(void) {
    s32 i;
    s32 row;

    i = 0;
    row = 0;
    if (gOptMenuKind < 3) {
        i = 2;
        row = 1;
    }
    for (; i < 6; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptMainRects[row][i].x;
        gSprites[i].y = gOptMainRects[row][i].y;
        gSprites[i].w = gOptMainRects[row][i].w;
        gSprites[i].h = gOptMainRects[row][i].h;
        gSprites[i].u = gOptMainRects[row][i].u;
        gSprites[i].v = gOptMainRects[row][i].v;
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 2);
    }
    if (gOptMenuPad & 0x10001000) {
        gOptMenu.s.unk0--;
        Snd_PlaySe(0);
        if (gOptMenu.s.unk0 < 0) {
            gOptMenu.s.unk0 = 2;
        }
        if (gOptMenuKind < 3 && gOptMenu.s.unk0 == 0) {
            gOptMenu.s.unk0 = 2;
        }
    }
    if (gOptMenuPad & 0x40004000) {
        gOptMenu.s.unk0++;
        Snd_PlaySe(0);
        if (gOptMenu.s.unk0 >= 3) {
            gOptMenu.s.unk0 = 0;
        }
        if (gOptMenuKind < 3 && gOptMenu.s.unk0 == 0) {
            gOptMenu.s.unk0 = 1;
        }
    }
    gSprites[gOptMenu.s.unk0 + 1].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.s.unk0 + 1], &gOt0[gActiveBuffer], 1);
    if (gOptMenuPad & 0x200020) {
        Snd_PlaySe(1);
        switch (gOptMenu.s.unk0) {
        case 0:
            gOptMenu.s.flags = 0x80000001;
            gOptMenu.s.sel = 0;
            if (gOptMenuPad == 0x200000) {
                gOptMenu.s.sel = 0x10;
            }
            break;
        case 1:
            gOptMenu.s.flags = 0x80000002;
            break;
        case 2:
            gOptMenu.s.flags = 0x80000003;
            break;
        }
    }
    if (gOptMenuPad & 0x8400840) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#else
/* US 0x8001C25C */
void OptMenu_Main(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptMainRects[0][i].x;
        gSprites[i].y = gOptMainRects[0][i].y;
        gSprites[i].w = gOptMainRects[0][i].w;
        gSprites[i].h = gOptMainRects[0][i].h;
        gSprites[i].u = gOptMainRects[0][i].u;
        gSprites[i].v = gOptMainRects[0][i].v;
        if (i >= 7) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 2);
    }
    if (gOptMenuPad & 0x10001000) {
        gOptMenu.s.unk0--;
        Snd_PlaySe(0);
        gOptMenu.s.unk0 &= 3;
    }
    if (gOptMenuPad & 0x40004000) {
        gOptMenu.s.unk0++;
        Snd_PlaySe(0);
        gOptMenu.s.unk0 &= 3;
    }
    i = gOptMenu.s.unk0;
    switch (i) {
    case 0:
        gSprites[1].cy += 1;
        GsSortFastSprite(&gSprites[1], &gOt0[gActiveBuffer], 1);
        if (gOptMenuKind < 3) {
            gSprites[0].cy += 1;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
        break;
    case 1:
    case 2:
        i *= 2;
        gSprites[i].cy += 1;
        gSprites[i + 1].cy += 1;
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 1);
        GsSortFastSprite(&gSprites[i + 1], &gOt0[gActiveBuffer], 1);
        break;
    case 3:
        gSprites[6].cy += 1;
        GsSortFastSprite(&gSprites[6], &gOt0[gActiveBuffer], 1);
        break;
    }
    if (gOptMenuPad & 0x400040) {
        Snd_PlaySe(1);
        switch (gOptMenu.s.unk0) {
        case 0:
            if (gOptMenuKind == 1) {
                gOptMenu.s.flags = 0x80000003;
            } else {
                gOptMenu.s.cursor = 0;
                gOptMenu.s.flags = 0x80000004;
                gOptMenu.s.sel = 0;
            }
            break;
        case 1:
            gOptMenu.s.flags = 0x80000002;
            break;
        case 2:
            gOptMenu.s.flags = 0x80000005;
            break;
        case 3:
            gOptMenuResult = 1;
            break;
        }
    }
    if (gOptMenuPad & 0x100010) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#endif

#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
void Box_Set(s32 ot, s32 code, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void GsSortBoxFill(GsBOXF *obj, GsOT *ot, s32 pri);

#ifdef VERSION_JP
/* JP 0x8001ACAC: a different menu. It keeps no second texture index, and
   it masks other buttons for each kind. It draws 16 sprites in a lower
   box, and it does not test the cancel buttons. */
void OptMenu_Run(s32 mode, s32 kind, s32 tex) {
    s32 i;

    gOptMenuMode = mode;
    gOptMenuKind = kind;
    gOptMenuTex = tex;
    if (mode & 0x80000000) {
        gOptMenuMode = mode & 0xFF;
        gOptMenuResult = 0;
        gOptMenu.s.unk0 = 0;
        if (gOptMenuKind < 3) {
            gOptMenu.s.unk0 = 1;
        }
        gOptMenu.s.flags = 0x80000000;
        Snd_PlaySe(2);
    }
    gOptMenuPad = gPadPressed;
    gOptMenuPadHeld = gPadHeld;
    if (gOptMenuMode == 0) {
        gOptMenuPad = 0;
        gOptMenuPadHeld = 0;
    }
    switch (gOptMenuKind) {
    case 0:
    case 2:
        gOptMenuPad &= 0xF7FF;
        gOptMenuPadHeld &= 0xF7FF;
        break;
    case 1:
        gOptMenuPad &= 0xF7FFF7FF;
        gOptMenuPadHeld &= 0xF7FFF7FF;
        break;
    case 3:
        gOptMenuPad = (u16)gOptMenuPad;
        gOptMenuPadHeld = (u16)gOptMenuPadHeld;
        break;
    }
    Box_Set(gActiveBuffer, 0x60000000, -0x6F, -0x41, 0xDE, 0x8A, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], 3);
    for (i = 0; i < 16; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[0], 0, 0);
        gSprites[0].x = gOptMenuRects[i].x;
        gSprites[0].y = gOptMenuRects[i].y;
        gSprites[0].w = gOptMenuRects[i].w;
        gSprites[0].h = gOptMenuRects[i].h;
        gSprites[0].u = gOptMenuRects[i].u;
        gSprites[0].v = gOptMenuRects[i].v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    }
    gOptMenuPageFunc = gOptMenuPageFuncs[gOptMenu.s.flags & 0xF];
    gOptMenuPageFunc();
}
#else
/* US 0x8001BF7C */
void OptMenu_Run(s32 mode, s32 kind, s32 tex) {
    s32 i;

    gOptMenuMode = mode;
    gOptMenuKind = kind;
    gOptMenuTex = tex;
    gOptMenuKeyTex = tex + 1;
    if (mode & 0x80000000) {
        gOptMenuMode = mode & 0xFF;
        gOptMenuResult = 0;
        gOptMenu.s.unk0 = 0;
        gOptMenu.s.flags = 0x80000000;
        Snd_PlaySe(2);
        if (gOptMenuKind == 3) {
            gOptMenu.s.sel = 0;
            gOptMenu.s.flags = 0x80000001;
        }
        if (gOptMenuKind == 4) {
            gOptMenu.s.sel = 0x10;
            gOptMenu.s.flags = 0x80000001;
        }
    }
    gOptMenuPad = gPadPressed;
    gOptMenuPadHeld = gPadHeld;
    if (gOptMenuMode == 0) {
        gOptMenuPad = 0;
        gOptMenuPadHeld = 0;
    }
    switch (gOptMenuKind) {
    case 0:
    case 2:
    case 3:
    case 5:
        gOptMenuPad = (u16)gOptMenuPad;
        gOptMenuPadHeld = (u16)gOptMenuPadHeld;
        break;
    case 4:
        gOptMenuPad &= 0xFFFF0000;
        gOptMenuPadHeld &= 0xFFFF0000;
        break;
    }
    Box_Set(gActiveBuffer, 0x60000000, -0x6F, -0x41, 0xDE, 0x92, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], 3);
    for (i = 0; i < 18; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[0], 0, 0);
        gSprites[0].x = gOptMenuRects[i].x;
        gSprites[0].y = gOptMenuRects[i].y;
        gSprites[0].w = gOptMenuRects[i].w;
        gSprites[0].h = gOptMenuRects[i].h;
        gSprites[0].u = gOptMenuRects[i].u;
        gSprites[0].v = gOptMenuRects[i].v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
    }
    gOptMenuPageFunc = gOptMenuPageFuncs[gOptMenu.s.flags & 0xF];
    gOptMenuPageFunc();
    if (gOptMenuPad & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#endif

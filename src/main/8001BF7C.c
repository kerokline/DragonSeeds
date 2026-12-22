#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    u32 length;
    void *org;
    u32 offset;
    u32 point;
    void *tag;
} GsOT;

typedef struct {
    s16 x, y;
    u16 w, h;
    u8 u, pad9;
    u8 v, padB;
} SpriteRect;

typedef struct {
    s32 unk0;
    s32 flags;
    s32 cursor;
    s32 sel;
} MenuState;

typedef struct {
    u8 data[16];
} Obj16;

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
void Box_Set(s32 ot, s32 code, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void GsSortBoxFill(Obj16 *obj, GsOT *ot, s32 pri);
extern MenuState gOptMenu;
extern s32 D_80093870;
extern s32 gOptMenuResult;
extern s32 gOptMenuKind;
extern void (*D_800938A0)(void);
extern u32 D_800938A4;
extern u32 D_800938A8;
extern s32 D_800938B0;
extern s32 D_800938B4;
extern u32 gPadPressed;
extern u32 gPadHeld;
extern void (*D_80052388[])(void);
extern Obj16 gBoxes[];
extern const SpriteRect D_800116D0[];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];

#ifdef VERSION_JP
/* JP 0x8001ACAC: a different menu. It keeps no second texture index, and
   it masks other buttons for each kind. It draws 16 sprites in a lower
   box, and it does not test the cancel buttons. */
void OptMenu_Run(s32 mode, s32 kind, s32 tex) {
    s32 i;

    D_80093870 = mode;
    gOptMenuKind = kind;
    D_800938B0 = tex;
    if (mode & 0x80000000) {
        D_80093870 = mode & 0xFF;
        gOptMenuResult = 0;
        gOptMenu.unk0 = 0;
        if (gOptMenuKind < 3) {
            gOptMenu.unk0 = 1;
        }
        gOptMenu.flags = 0x80000000;
        Snd_PlaySe(2);
    }
    D_800938A8 = gPadPressed;
    D_800938A4 = gPadHeld;
    if (D_80093870 == 0) {
        D_800938A8 = 0;
        D_800938A4 = 0;
    }
    switch (gOptMenuKind) {
    case 0:
    case 2:
        D_800938A8 &= 0xF7FF;
        D_800938A4 &= 0xF7FF;
        break;
    case 1:
        D_800938A8 &= 0xF7FFF7FF;
        D_800938A4 &= 0xF7FFF7FF;
        break;
    case 3:
        D_800938A8 = (u16)D_800938A8;
        D_800938A4 = (u16)D_800938A4;
        break;
    }
    Box_Set(D_800972FC, 0x60000000, -0x6F, -0x41, 0xDE, 0x8A, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[D_800972FC], &gOt0[D_800972FC], 3);
    for (i = 0; i < 16; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[0], 0, 0);
        gSprites[0].x = D_800116D0[i].x;
        gSprites[0].y = D_800116D0[i].y;
        gSprites[0].w = D_800116D0[i].w;
        gSprites[0].h = D_800116D0[i].h;
        gSprites[0].u = D_800116D0[i].u;
        gSprites[0].v = D_800116D0[i].v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
    }
    D_800938A0 = D_80052388[gOptMenu.flags & 0xF];
    D_800938A0();
}
#else
/* US 0x8001BF7C */
void OptMenu_Run(s32 mode, s32 kind, s32 tex) {
    s32 i;

    D_80093870 = mode;
    gOptMenuKind = kind;
    D_800938B0 = tex;
    D_800938B4 = tex + 1;
    if (mode & 0x80000000) {
        D_80093870 = mode & 0xFF;
        gOptMenuResult = 0;
        gOptMenu.unk0 = 0;
        gOptMenu.flags = 0x80000000;
        Snd_PlaySe(2);
        if (gOptMenuKind == 3) {
            gOptMenu.sel = 0;
            gOptMenu.flags = 0x80000001;
        }
        if (gOptMenuKind == 4) {
            gOptMenu.sel = 0x10;
            gOptMenu.flags = 0x80000001;
        }
    }
    D_800938A8 = gPadPressed;
    D_800938A4 = gPadHeld;
    if (D_80093870 == 0) {
        D_800938A8 = 0;
        D_800938A4 = 0;
    }
    switch (gOptMenuKind) {
    case 0:
    case 2:
    case 3:
    case 5:
        D_800938A8 = (u16)D_800938A8;
        D_800938A4 = (u16)D_800938A4;
        break;
    case 4:
        D_800938A8 &= 0xFFFF0000;
        D_800938A4 &= 0xFFFF0000;
        break;
    }
    Box_Set(D_800972FC, 0x60000000, -0x6F, -0x41, 0xDE, 0x92, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[D_800972FC], &gOt0[D_800972FC], 3);
    for (i = 0; i < 18; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[0], 0, 0);
        gSprites[0].x = D_800116D0[i].x;
        gSprites[0].y = D_800116D0[i].y;
        gSprites[0].w = D_800116D0[i].w;
        gSprites[0].h = D_800116D0[i].h;
        gSprites[0].u = D_800116D0[i].u;
        gSprites[0].v = D_800116D0[i].v;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
    }
    D_800938A0 = D_80052388[gOptMenu.flags & 0xF];
    D_800938A0();
    if (D_800938A8 & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#endif

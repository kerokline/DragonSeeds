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

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
extern MenuState gOptMenu;
extern s32 D_800938B0;
extern const SpriteRect D_80011838[];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A8;
extern s32 gOptMenuResult;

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

    if (gOptMenu.flags < 0) {
        gOptMenu.flags &= 0x7FFFFFFF;
        gOptMenu.cursor = 1;
    }
    Tex_SetSprite(D_800938B0, &gSprites[0], 0, 0);
    gSprites[0].x = C654_X0;
    gSprites[0].y = -56;
    gSprites[0].w = 24;
    gSprites[0].h = 16;
    gSprites[0].u = 0xD0;
    gSprites[0].v = 16;
    gSprites[0].cy++;
    if (gOptMenu.sel != 0) {
        gSprites[0].u = 0xE8;
    }
    GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
    for (i = 0, j = 1; i < C654_ITEMS; i++, j++) {
        Tex_SetSprite(D_800938B0, &gSprites[j], 0, 0);
        gSprites[j].x = D_80011838[i].x;
        gSprites[j].y = D_80011838[i].y;
        gSprites[j].w = D_80011838[i].w;
        gSprites[j].h = D_80011838[i].h;
        gSprites[j].u = D_80011838[i].u;
        gSprites[j].v = D_80011838[i].v;
#ifndef VERSION_JP
        if (i >= 4) {
            gSprites[j].cy += 2;
        }
#endif
        GsSortFastSprite(&gSprites[j], &gOt0[D_800972FC], 2);
    }
    gSprites[gOptMenu.cursor + C654_CURSOR].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.cursor + C654_CURSOR], &gOt0[D_800972FC], 1);
    if (D_800938A8 & ((0x1000 << gOptMenu.sel) | (0x4000 << gOptMenu.sel))) {
        Snd_PlaySe(0);
        gOptMenu.cursor ^= 1;
    }
#ifdef VERSION_JP
    if (D_800938A8 & (0x20 << gOptMenu.sel)) {
        if (gOptMenu.cursor == 0) {
            gOptMenuResult = 2;
            if (gOptMenu.sel > 0) {
                gOptMenuResult = 3;
            }
        } else {
            gOptMenu.flags = 0x80000000;
            Snd_PlaySe(4);
        }
    }
    if (D_800938A8 & (0x800 << gOptMenu.sel)) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
    if (D_800938A8 & (0x40 << gOptMenu.sel)) {
        Snd_PlaySe(4);
        gOptMenu.flags = 0x80000000;
    }
#else
    if (D_800938A8 & (0x40 << gOptMenu.sel)) {
        Snd_PlaySe(1);
        if (gOptMenu.cursor == 0) {
            gOptMenuResult = 2;
            if (gOptMenu.sel > 0) {
                gOptMenuResult = 3;
            }
        } else {
            gOptMenuResult = 1;
        }
    }
    if (D_800938A8 & (0x10 << gOptMenu.sel)) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
#endif
}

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
extern const SpriteRect D_80011A9C[];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A8;
extern s32 gOptMenuResult;

/* US 0x8001D180 */
void OptMenu_KeyPickPlayer(void) {
    s32 i;

    if (gOptMenu.flags < 0) {
        gOptMenu.flags &= 0x7FFFFFFF;
        gOptMenu.cursor = 0;
    }
    for (i = 0; i < 8; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_80011A9C[i].x;
        gSprites[i].y = D_80011A9C[i].y;
        gSprites[i].w = D_80011A9C[i].w;
        gSprites[i].h = D_80011A9C[i].h;
        gSprites[i].u = D_80011A9C[i].u;
        gSprites[i].v = D_80011A9C[i].v;
        if (i < 2) {
            gSprites[i].cy++;
        }
        if (i >= 5) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 2);
    }
    gSprites[gOptMenu.cursor + 2].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.cursor + 2], &gOt0[D_800972FC], 1);
    if (D_800938A8 & 0x400040) {
        Snd_PlaySe(1);
        switch (gOptMenu.cursor) {
        case 0:
        case 1:
            gOptMenu.sel = gOptMenu.cursor;
            gOptMenu.flags = 0x80000004;
            break;
        case 2:
            gOptMenuResult = 1;
            break;
        }
    }
    if (D_800938A8 & 0x10001000) {
        gOptMenu.cursor--;
        Snd_PlaySe(0);
        if (gOptMenu.cursor < 0) {
            gOptMenu.cursor = 2;
        }
    }
    if (D_800938A8 & 0x40004000) {
        gOptMenu.cursor++;
        Snd_PlaySe(0);
        if (gOptMenu.cursor >= 3) {
            gOptMenu.cursor = 0;
        }
    }
    if (D_800938A8 & 0x100010) {
        gOptMenu.flags = 0x80000000;
        Snd_PlaySe(4);
    }
}

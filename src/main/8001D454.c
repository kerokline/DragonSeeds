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
    s32 mode;
} MenuState;

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
extern MenuState gOptMenu;
extern s32 D_800938B0;
extern const SpriteRect D_80011AFC[];
extern const SpriteRect D_80011B68[];
extern const SpriteRect D_80011B80[];
typedef struct {
    u8 pad[4];
    u8 tex[4];
} Player;

extern Player gOptions;
extern s32 D_800938B4;
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A8;
extern s32 gOptMenuResult;
extern s32 gOptMenuKind;

/* US 0x8001D454 */
void OptMenu_KeyConfig(void) {
    s32 i;
    s32 sel;
    u32 v;
    s32 m;

    if (gOptMenu.flags < 0) {
        gOptMenu.flags &= 0x7FFFFFFF;
        gOptMenu.mode = 0;
    }
    sel = gOptMenu.sel;
    for (i = 0; i < 9; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_80011AFC[i].x;
        gSprites[i].y = D_80011AFC[i].y;
        gSprites[i].w = D_80011AFC[i].w;
        gSprites[i].h = D_80011AFC[i].h;
        gSprites[i].u = D_80011AFC[i].u;
        gSprites[i].v = D_80011AFC[i].v;
        if (i < 2) {
            gSprites[i].cy++;
        }
        if (i >= 6) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 2);
    }
    Tex_SetSprite(D_800938B0, &gSprites[0], 0, 0);
    gSprites[0].x = D_80011B68[sel].x;
    gSprites[0].y = D_80011B68[sel].y;
    gSprites[0].w = D_80011B68[sel].w;
    gSprites[0].h = D_80011B68[sel].h;
    gSprites[0].u = D_80011B68[sel].u;
    gSprites[0].v = D_80011B68[sel].v;
    gSprites[0].cy++;
    GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
    Tex_SetSprite(D_800938B0, &gSprites[0], 0, 0);
    gSprites[0].x = -24;
    gSprites[0].y = -41;
    gSprites[0].w = 16;
    gSprites[0].h = 16;
    gSprites[0].u = gOptions.tex[sel] << 4;
    gSprites[0].v = 0xE0;
    GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
    if (D_800938A8 & 0x50005000) {
        Snd_PlaySe(0);
        gOptMenu.mode ^= 1;
    }
    m = gOptMenu.mode;
    switch (m) {
    case 0:
        gSprites[0].cy += 1;
        gSprites[2].cy += 1;
        gSprites[3].cy += 1;
        gSprites[4].cy += 1;
        GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        GsSortFastSprite(&gSprites[2], &gOt0[D_800972FC], 1);
        GsSortFastSprite(&gSprites[3], &gOt0[D_800972FC], 1);
        GsSortFastSprite(&gSprites[4], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0x80008000) {
            Snd_PlaySe(1);
            gOptions.tex[sel] = (gOptions.tex[sel] - 1) & 3;
        }
        if (D_800938A8 & 0x20002000) {
            Snd_PlaySe(1);
            gOptions.tex[sel] = (gOptions.tex[sel] + 1) & 3;
        }
        break;
    case 1:
        gSprites[5].cy += 1;
        GsSortFastSprite(&gSprites[5], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = m;
        }
        break;
    }
    i = gOptions.tex[sel] >= 2;
    v = gOptions.tex[sel] & 1;
    Tex_SetSprite(D_800938B4 + i, &gSprites[0], 0, 0);
    gSprites[0].x = D_80011B80[v].x;
    gSprites[0].y = D_80011B80[v].y;
    gSprites[0].w = D_80011B80[v].w;
    gSprites[0].h = D_80011B80[v].h;
    gSprites[0].u += D_80011B80[v].u;
    gSprites[0].v += D_80011B80[v].v;
    GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 2);
    if (D_800938A8 & 0x100010) {
        Snd_PlaySe(4);
        if (gOptMenuKind == 1) {
            gOptMenu.flags = 3;
        } else {
            gOptMenu.flags = 0x80000000;
        }
    }
}

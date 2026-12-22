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
#ifdef VERSION_JP
extern const SpriteRect D_800117C0[2][6];
#else
extern const SpriteRect D_800117C0[];
#endif
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A8;
extern s32 gOptMenuResult;
extern s32 gOptMenuKind;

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
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_800117C0[row][i].x;
        gSprites[i].y = D_800117C0[row][i].y;
        gSprites[i].w = D_800117C0[row][i].w;
        gSprites[i].h = D_800117C0[row][i].h;
        gSprites[i].u = D_800117C0[row][i].u;
        gSprites[i].v = D_800117C0[row][i].v;
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 2);
    }
    if (D_800938A8 & 0x10001000) {
        gOptMenu.unk0--;
        Snd_PlaySe(0);
        if (gOptMenu.unk0 < 0) {
            gOptMenu.unk0 = 2;
        }
        if (gOptMenuKind < 3 && gOptMenu.unk0 == 0) {
            gOptMenu.unk0 = 2;
        }
    }
    if (D_800938A8 & 0x40004000) {
        gOptMenu.unk0++;
        Snd_PlaySe(0);
        if (gOptMenu.unk0 >= 3) {
            gOptMenu.unk0 = 0;
        }
        if (gOptMenuKind < 3 && gOptMenu.unk0 == 0) {
            gOptMenu.unk0 = 1;
        }
    }
    gSprites[gOptMenu.unk0 + 1].cy += 1;
    GsSortFastSprite(&gSprites[gOptMenu.unk0 + 1], &gOt0[D_800972FC], 1);
    if (D_800938A8 & 0x200020) {
        Snd_PlaySe(1);
        switch (gOptMenu.unk0) {
        case 0:
            gOptMenu.flags = 0x80000001;
            gOptMenu.sel = 0;
            if (D_800938A8 == 0x200000) {
                gOptMenu.sel = 0x10;
            }
            break;
        case 1:
            gOptMenu.flags = 0x80000002;
            break;
        case 2:
            gOptMenu.flags = 0x80000003;
            break;
        }
    }
    if (D_800938A8 & 0x8400840) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#else
/* US 0x8001C25C */
void OptMenu_Main(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_800117C0[i].x;
        gSprites[i].y = D_800117C0[i].y;
        gSprites[i].w = D_800117C0[i].w;
        gSprites[i].h = D_800117C0[i].h;
        gSprites[i].u = D_800117C0[i].u;
        gSprites[i].v = D_800117C0[i].v;
        if (i >= 7) {
            gSprites[i].cy += 2;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 2);
    }
    if (D_800938A8 & 0x10001000) {
        gOptMenu.unk0--;
        Snd_PlaySe(0);
        gOptMenu.unk0 &= 3;
    }
    if (D_800938A8 & 0x40004000) {
        gOptMenu.unk0++;
        Snd_PlaySe(0);
        gOptMenu.unk0 &= 3;
    }
    i = gOptMenu.unk0;
    switch (i) {
    case 0:
        gSprites[1].cy += 1;
        GsSortFastSprite(&gSprites[1], &gOt0[D_800972FC], 1);
        if (gOptMenuKind < 3) {
            gSprites[0].cy += 1;
            GsSortFastSprite(&gSprites[0], &gOt0[D_800972FC], 1);
        }
        break;
    case 1:
    case 2:
        i *= 2;
        gSprites[i].cy += 1;
        gSprites[i + 1].cy += 1;
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 1);
        GsSortFastSprite(&gSprites[i + 1], &gOt0[D_800972FC], 1);
        break;
    case 3:
        gSprites[6].cy += 1;
        GsSortFastSprite(&gSprites[6], &gOt0[D_800972FC], 1);
        break;
    }
    if (D_800938A8 & 0x400040) {
        Snd_PlaySe(1);
        switch (gOptMenu.unk0) {
        case 0:
            if (gOptMenuKind == 1) {
                gOptMenu.flags = 0x80000003;
            } else {
                gOptMenu.cursor = 0;
                gOptMenu.flags = 0x80000004;
                gOptMenu.sel = 0;
            }
            break;
        case 1:
            gOptMenu.flags = 0x80000002;
            break;
        case 2:
            gOptMenu.flags = 0x80000005;
            break;
        case 3:
            gOptMenuResult = 1;
            break;
        }
    }
    if (D_800938A8 & 0x100010) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
}
#endif

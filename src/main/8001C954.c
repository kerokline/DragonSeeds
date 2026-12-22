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
    s32 v[8];
} MenuState;

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
extern MenuState gOptMenu;
extern s32 D_800938B0;
extern const SpriteRect D_8001188C[];
extern const SpriteRect D_8001191C[][6];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A8;
extern s32 gOptMenuResult;
extern s32 gOptMenuKind;
extern u8 gOptions[];

/* JP 0x8001B5B8 draws eight sprites in the first loop, not twelve, has
 * four menu lines, not five, and reads other buttons. */
#ifdef VERSION_JP
#define C954_FIRST 8
#define C954_SP 8
#define C954_ROW 3
/* The Cygnus compiler adds the offset of v[3] and v[4] to the base before
 * the index only when the C does it first. */
#define C954_V3(i) (&gOptMenu.v[3])[i]
#define C954_V4(i) (&gOptMenu.v[4])[i]
#else
#define C954_FIRST 9
#define C954_SP 9
#define C954_ROW 4
#define C954_V3(i) gOptMenu.v[(i) + 3]
#define C954_V4(i) gOptMenu.v[(i) + 4]
#endif

/* US 0x8001C954 */
void OptMenu_BattleConfig(void) {
    s32 i;

    if (gOptMenu.v[1] < 0) {
        gOptMenu.v[1] &= 0x7FFFFFFF;
        gOptMenu.v[2] = 0;
        gOptMenu.v[3] = gOptions[0] & 1;
        gOptMenu.v[4] = (gOptions[0] >> 4) & 1;
        gOptMenu.v[5] = gOptions[1];
        gOptMenu.v[6] = gOptions[2];
        gOptMenu.v[7] = gOptions[3];
    }
    for (i = 0; i < C954_FIRST; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_8001188C[i].x;
        gSprites[i].y = D_8001188C[i].y;
        gSprites[i].w = D_8001188C[i].w;
        gSprites[i].h = D_8001188C[i].h;
        gSprites[i].u = D_8001188C[i].u;
        gSprites[i].v = D_8001188C[i].v;
#ifdef VERSION_JP
        if (i == 0) {
#else
        if (i < 2) {
#endif
            gSprites[i].cy++;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[D_800972FC], 2);
    }
#ifndef VERSION_JP
    for (i = 9; i < 12; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[9], 0, 0);
        gSprites[9].x = D_8001188C[i].x;
        gSprites[9].y = D_8001188C[i].y;
        gSprites[9].w = D_8001188C[i].w;
        gSprites[9].h = D_8001188C[i].h;
        gSprites[9].u = D_8001188C[i].u;
        gSprites[9].v = D_8001188C[i].v;
        gSprites[9].cy += 2;
        GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 2);
    }
#endif
    if (D_800938A8 & 0x10001000) {
        gOptMenu.v[2]--;
        Snd_PlaySe(0);
#ifdef VERSION_JP
        if (gOptMenuKind == 2 && gOptMenu.v[2] == 2) {
#else
        if ((gOptMenuKind == 2 || gOptMenuKind == 5) && gOptMenu.v[2] == 2) {
#endif
            gOptMenu.v[2] = 1;
        }
        if (gOptMenu.v[2] < 0) {
            gOptMenu.v[2] = C954_ROW;
        }
    }
    if (D_800938A8 & 0x40004000) {
        gOptMenu.v[2]++;
        Snd_PlaySe(0);
#ifdef VERSION_JP
        if (gOptMenuKind == 2 && gOptMenu.v[2] == 2) {
#else
        if ((gOptMenuKind == 2 || gOptMenuKind == 5) && gOptMenu.v[2] == 2) {
#endif
            gOptMenu.v[2] = 3;
        }
        if (gOptMenu.v[2] > C954_ROW) {
            gOptMenu.v[2] = 0;
        }
    }
    switch (gOptMenu.v[2]) {
    case 0:
        gSprites[C954_ROW - 2].cy++;
        GsSortFastSprite(&gSprites[C954_ROW - 2], &gOt0[D_800972FC], 1);
        gSprites[C954_ROW - 1].cy++;
        GsSortFastSprite(&gSprites[C954_ROW - 1], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0xA000) {
            gOptMenu.v[3] ^= 1;
            Snd_PlaySe(1);
        }
        if (gOptMenuKind == 1 || gOptMenuKind == 4) {
            gSprites[C954_ROW].cy++;
            GsSortFastSprite(&gSprites[C954_ROW], &gOt0[D_800972FC], 1);
            if (D_800938A8 & 0xA0000000) {
                gOptMenu.v[4] ^= 1;
                Snd_PlaySe(1);
            }
        }
        break;
    case 1:
    case 2:
        gSprites[gOptMenu.v[2] + C954_ROW].cy++;
        GsSortFastSprite(&gSprites[gOptMenu.v[2] + C954_ROW], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0x80008000) {
            C954_V4(gOptMenu.v[2])--;
            C954_V4(gOptMenu.v[2]) &= 3;
            Snd_PlaySe(1);
        }
        if (D_800938A8 & 0x20002000) {
            C954_V4(gOptMenu.v[2])++;
            C954_V4(gOptMenu.v[2]) &= 3;
            Snd_PlaySe(1);
        }
        break;
    case 3:
        gSprites[7].cy++;
        GsSortFastSprite(&gSprites[7], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0xA000A000) {
            gOptMenu.v[7] ^= 1;
            Snd_PlaySe(1);
        }
        break;
#ifndef VERSION_JP
    case 4:
        gSprites[8].cy++;
        GsSortFastSprite(&gSprites[8], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = 1;
        }
        break;
#endif
    }
    for (i = 0; i < 5; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[C954_SP], 0, 0);
        gSprites[C954_SP].x = D_8001191C[i][C954_V3(i)].x;
        gSprites[C954_SP].y = D_8001191C[i][0].y;
        gSprites[C954_SP].w = D_8001191C[i][C954_V3(i)].w;
        gSprites[C954_SP].h = D_8001191C[i][0].h;
        gSprites[C954_SP].u = D_8001191C[i][C954_V3(i)].u;
        gSprites[C954_SP].v = D_8001191C[i][C954_V3(i)].v;
        GsSortFastSprite(&gSprites[C954_SP], &gOt0[D_800972FC], 1);
    }
    {
    u8 t = gOptMenu.v[3] | (gOptMenu.v[4] << 4);
    gOptions[0] = t;
    }
    gOptions[1] = gOptMenu.v[5];
    gOptions[2] = gOptMenu.v[6];
    gOptions[3] = gOptMenu.v[7];
#ifdef VERSION_JP
    if (D_800938A8 & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
    if (D_800938A8 & 0x400040) {
#else
    if (D_800938A8 & 0x100010) {
#endif
        gOptMenu.v[1] = 0x80000000;
        Snd_PlaySe(4);
    }
}

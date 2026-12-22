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
void Snd_PlayBgm(s32 arg);
void Snd_ResumeXa(void);
void Snd_ApplyOutputMode(void);
void Snd_StopBgm(s32 arg);
void Snd_StopXa(void);
void Snd_ApplyBgmVolume(void);
extern MenuState gOptMenu;
extern s32 D_800938B0;
extern const SpriteRect D_80011B98[];
extern const SpriteRect D_80011C28[];
extern const SpriteRect D_80011C40[];
extern GsSPRITE gSprites[];
extern s16 D_800972FC;
extern GsOT gOt0[];
extern u32 D_800938A4;
extern u32 D_800938A8;
extern s32 gOptMenuResult;
extern s32 gOptMenuKind;
extern u8 gSoundOptions[];

/* JP 0x8001BCA8 draws eight sprites first, not twelve, has three menu
 * lines, not four, and reads other buttons. */
#ifdef VERSION_JP
#define D990_ROW 2
#define D990_LAST 5
/* The Cygnus compiler adds the offset of v[2] to the base before the index
 * only when the C does it first. */
#define D990_V2(i) (&gOptMenu.v[2])[i]
#define D990_V3(i) (&gOptMenu.v[3])[i]
#else
#define D990_ROW 3
#define D990_LAST 6
#define D990_V2(i) gOptMenu.v[(i) + 2]
#define D990_V3(i) gOptMenu.v[(i) + 3]
#endif

/* US 0x8001D990 */
void OptMenu_SoundConfig(void) {
    s32 i;
    s32 j;

    if (gOptMenu.v[1] < 0) {
        gOptMenu.v[1] &= 0x7FFFFFFF;
        gOptMenu.v[2] = 0;
        gOptMenu.v[3] = gSoundOptions[1];
        gOptMenu.v[4] = gSoundOptions[2];
        if (gOptMenuKind > 0) {
            if (gOptMenuKind < 3) {
                Snd_PlayBgm(0);
            } else if (gOptMenuKind < D990_LAST) {
                Snd_ResumeXa();
            }
        }
    }
    for (i = 0; i < 8; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[i], 0, 0);
        gSprites[i].x = D_80011B98[i].x;
        gSprites[i].y = D_80011B98[i].y;
        gSprites[i].w = D_80011B98[i].w;
        gSprites[i].h = D_80011B98[i].h;
        gSprites[i].u = D_80011B98[i].u;
        gSprites[i].v = D_80011B98[i].v;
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
    for (i = 8; i < 12; i++) {
        Tex_SetSprite(D_800938B0, &gSprites[9], 0, 0);
        gSprites[9].x = D_80011B98[i].x;
        gSprites[9].y = D_80011B98[i].y;
        gSprites[9].w = D_80011B98[i].w;
        gSprites[9].h = D_80011B98[i].h;
        gSprites[9].u = D_80011B98[i].u;
        gSprites[9].v = D_80011B98[i].v;
        gSprites[9].cy += 2;
        GsSortFastSprite(&gSprites[9], &gOt0[D_800972FC], 2);
    }
#endif
    if (D_800938A8 & 0x10001000) {
        gOptMenu.v[2]--;
        Snd_PlaySe(0);
#ifdef VERSION_JP
        if (gOptMenu.v[2] < 0) {
            gOptMenu.v[2] = 2;
        }
#else
        gOptMenu.v[2] &= 3;
#endif
    }
    if (D_800938A8 & 0x40004000) {
        gOptMenu.v[2]++;
        Snd_PlaySe(0);
#ifdef VERSION_JP
        if (gOptMenu.v[2] >= 3) {
            gOptMenu.v[2] = 0;
        }
#else
        gOptMenu.v[2] &= 3;
#endif
    }
    switch (gOptMenu.v[2]) {
    case 0:
        gSprites[D990_ROW - 1].cy++;
        GsSortFastSprite(&gSprites[D990_ROW - 1], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0xA000A000) {
            gSoundOptions[3] ^= 1;
            Snd_ApplyOutputMode();
            Snd_PlaySe(1);
        }
        break;
    case 1:
    case 2:
#ifdef VERSION_JP
        /* REFACTOR(layout): a shift, not "* 2", keeps the two shifts of
         * the Cygnus multiply by 72 */
        gSprites[gOptMenu.v[2] << 1].cy++;
        j = gOptMenu.v[2] << 1;
        GsSortFastSprite(&gSprites[j], &gOt0[D_800972FC], 1);
#else
        gSprites[gOptMenu.v[2] * 2 + 1].cy++;
        j = gOptMenu.v[2] * 2;
        GsSortFastSprite(&gSprites[j + 1], &gOt0[D_800972FC], 1);
#endif
        if (D_800938A4 & 0x80008000) {
            D990_V2(gOptMenu.v[2])--;
            if (D990_V2(gOptMenu.v[2]) < 0) {
                D990_V2(gOptMenu.v[2]) = 0;
            }
        }
        if (D_800938A4 & 0x20002000) {
            D990_V2(gOptMenu.v[2])++;
            if (D990_V2(gOptMenu.v[2]) >= 0x80) {
                D990_V2(gOptMenu.v[2]) = 0x7F;
            }
        }
        if (D_800938A4 & 0x40004) {
            D990_V2(gOptMenu.v[2]) -= 2;
            if (D990_V2(gOptMenu.v[2]) < 0) {
                D990_V2(gOptMenu.v[2]) = 0;
            }
        }
        if (D_800938A4 & 0x80008) {
            D990_V2(gOptMenu.v[2]) += 2;
            if (D990_V2(gOptMenu.v[2]) >= 0x80) {
                D990_V2(gOptMenu.v[2]) = 0x7F;
            }
        }
        break;
#ifndef VERSION_JP
    case 3:
        gSprites[7].cy++;
        GsSortFastSprite(&gSprites[7], &gOt0[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = 1;
            if (gOptMenuKind > 0) {
                if (gOptMenuKind < 3) {
                    Snd_StopBgm(0);
                } else if (gOptMenuKind < 5) {
                    Snd_StopXa();
                }
            }
        }
        break;
#endif
    }
    i = 0;
    gSoundOptions[1] = gOptMenu.v[3];
    gSoundOptions[2] = gOptMenu.v[4];
    Snd_ApplyBgmVolume();
    Tex_SetSprite(D_800938B0, &gSprites[5], 0, 0);
    gSprites[5].x = D_80011C28[gSoundOptions[3]].x;
    gSprites[5].y = D_80011C28[gSoundOptions[3]].y;
    gSprites[5].w = D_80011C28[gSoundOptions[3]].w;
    gSprites[5].h = D_80011C28[gSoundOptions[3]].h;
    gSprites[5].u = D_80011C28[gSoundOptions[3]].u;
    gSprites[5].v = D_80011C28[gSoundOptions[3]].v;
    GsSortFastSprite(&gSprites[5], &gOt0[D_800972FC], 1);
    for (j = 6; i < 2; i++, j++) {
        Tex_SetSprite(D_800938B0, &gSprites[j], 0, 0);
        gSprites[j].x = D_80011C40[i].x;
        gSprites[j].y = D_80011C40[i].y;
        gSprites[j].w = D990_V3(i) + 8;
        gSprites[j].h = D_80011C40[i].h;
        gSprites[j].u = D_80011C40[i].u;
        gSprites[j].v = D_80011C40[i].v;
        GsSortFastSprite(&gSprites[j], &gOt0[D_800972FC], 1);
    }
    if (D_800938A8 & 0x200020) {
        Snd_PlaySe(1);
    }
#ifdef VERSION_JP
    if (D_800938A8 & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 4;
    }
    if (D_800938A8 & 0x400040) {
#else
    if (D_800938A8 & 0x100010) {
#endif
        gOptMenu.v[1] = 0x80000000;
        Snd_PlaySe(4);
        if (gOptMenuKind > 0) {
            if (gOptMenuKind < 3) {
                Snd_StopBgm(0);
            } else if (gOptMenuKind < 5) {
                Snd_StopXa();
            }
        }
    }
}

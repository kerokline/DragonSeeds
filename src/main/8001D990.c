#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);
void Snd_PlayBgm(s32 arg);
void Snd_ResumeXa(void);
void Snd_ApplyOutputMode(void);
void Snd_PauseBgm(s32 arg);
void Snd_StopXa(void);
void Snd_ApplyBgmVolume(void);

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
        gOptMenu.v[3] = gSoundOptions.unk0[1];
        gOptMenu.v[4] = gSoundOptions.unk0[2];
        if (gOptMenuKind > 0) {
            if (gOptMenuKind < 3) {
                Snd_PlayBgm(0);
            } else if (gOptMenuKind < D990_LAST) {
                Snd_ResumeXa();
            }
        }
    }
    for (i = 0; i < 8; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptSoundRects[i].x;
        gSprites[i].y = gOptSoundRects[i].y;
        gSprites[i].w = gOptSoundRects[i].w;
        gSprites[i].h = gOptSoundRects[i].h;
        gSprites[i].u = gOptSoundRects[i].u;
        gSprites[i].v = gOptSoundRects[i].v;
#ifdef VERSION_JP
        if (i == 0) {
#else
        if (i < 2) {
#endif
            gSprites[i].cy++;
        }
        GsSortFastSprite(&gSprites[i], &gOt0[gActiveBuffer], 2);
    }
#ifndef VERSION_JP
    for (i = 8; i < 12; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[9], 0, 0);
        gSprites[9].x = gOptSoundRects[i].x;
        gSprites[9].y = gOptSoundRects[i].y;
        gSprites[9].w = gOptSoundRects[i].w;
        gSprites[9].h = gOptSoundRects[i].h;
        gSprites[9].u = gOptSoundRects[i].u;
        gSprites[9].v = gOptSoundRects[i].v;
        gSprites[9].cy += 2;
        GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 2);
    }
#endif
    if (gOptMenuPad & 0x10001000) {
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
    if (gOptMenuPad & 0x40004000) {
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
        GsSortFastSprite(&gSprites[D990_ROW - 1], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0xA000A000) {
            gSoundOptions.unk0[3] ^= 1;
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
        GsSortFastSprite(&gSprites[j], &gOt0[gActiveBuffer], 1);
#else
        gSprites[gOptMenu.v[2] * 2 + 1].cy++;
        j = gOptMenu.v[2] * 2;
        GsSortFastSprite(&gSprites[j + 1], &gOt0[gActiveBuffer], 1);
#endif
        if (gOptMenuPadHeld & 0x80008000) {
            D990_V2(gOptMenu.v[2])--;
            if (D990_V2(gOptMenu.v[2]) < 0) {
                D990_V2(gOptMenu.v[2]) = 0;
            }
        }
        if (gOptMenuPadHeld & 0x20002000) {
            D990_V2(gOptMenu.v[2])++;
            if (D990_V2(gOptMenu.v[2]) >= 0x80) {
                D990_V2(gOptMenu.v[2]) = 0x7F;
            }
        }
        if (gOptMenuPadHeld & 0x40004) {
            D990_V2(gOptMenu.v[2]) -= 2;
            if (D990_V2(gOptMenu.v[2]) < 0) {
                D990_V2(gOptMenu.v[2]) = 0;
            }
        }
        if (gOptMenuPadHeld & 0x80008) {
            D990_V2(gOptMenu.v[2]) += 2;
            if (D990_V2(gOptMenu.v[2]) >= 0x80) {
                D990_V2(gOptMenu.v[2]) = 0x7F;
            }
        }
        break;
#ifndef VERSION_JP
    case 3:
        gSprites[7].cy++;
        GsSortFastSprite(&gSprites[7], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = 1;
            if (gOptMenuKind > 0) {
                if (gOptMenuKind < 3) {
                    Snd_PauseBgm(0);
                } else if (gOptMenuKind < 5) {
                    Snd_StopXa();
                }
            }
        }
        break;
#endif
    }
    i = 0;
    gSoundOptions.unk0[1] = gOptMenu.v[3];
    gSoundOptions.unk0[2] = gOptMenu.v[4];
    Snd_ApplyBgmVolume();
    Tex_SetSprite(gOptMenuTex, &gSprites[5], 0, 0);
    gSprites[5].x = gOptSoundModeRects[gSoundOptions.unk0[3]].x;
    gSprites[5].y = gOptSoundModeRects[gSoundOptions.unk0[3]].y;
    gSprites[5].w = gOptSoundModeRects[gSoundOptions.unk0[3]].w;
    gSprites[5].h = gOptSoundModeRects[gSoundOptions.unk0[3]].h;
    gSprites[5].u = gOptSoundModeRects[gSoundOptions.unk0[3]].u;
    gSprites[5].v = gOptSoundModeRects[gSoundOptions.unk0[3]].v;
    GsSortFastSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
    for (j = 6; i < 2; i++, j++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[j], 0, 0);
        gSprites[j].x = gOptSoundBarRects[i].x;
        gSprites[j].y = gOptSoundBarRects[i].y;
        gSprites[j].w = D990_V3(i) + 8;
        gSprites[j].h = gOptSoundBarRects[i].h;
        gSprites[j].u = gOptSoundBarRects[i].u;
        gSprites[j].v = gOptSoundBarRects[i].v;
        GsSortFastSprite(&gSprites[j], &gOt0[gActiveBuffer], 1);
    }
    if (gOptMenuPad & 0x200020) {
        Snd_PlaySe(1);
    }
#ifdef VERSION_JP
    if (gOptMenuPad & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 4;
    }
    if (gOptMenuPad & 0x400040) {
#else
    if (gOptMenuPad & 0x100010) {
#endif
        gOptMenu.v[1] = 0x80000000;
        Snd_PlaySe(4);
        if (gOptMenuKind > 0) {
            if (gOptMenuKind < 3) {
                Snd_PauseBgm(0);
            } else if (gOptMenuKind < 5) {
                Snd_StopXa();
            }
        }
    }
}

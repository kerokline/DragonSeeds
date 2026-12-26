#include "common.h"
#include "exe.h"

void Tex_SetSprite(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void GsSortFastSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void Snd_PlaySe(s32 se);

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
        gOptMenu.v[3] = gOptions.unk0[0] & 1;
        gOptMenu.v[4] = (gOptions.unk0[0] >> 4) & 1;
        gOptMenu.v[5] = gOptions.unk0[1];
        gOptMenu.v[6] = gOptions.unk0[2];
        gOptMenu.v[7] = gOptions.unk0[3];
    }
    for (i = 0; i < C954_FIRST; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[i], 0, 0);
        gSprites[i].x = gOptBattleRects[i].x;
        gSprites[i].y = gOptBattleRects[i].y;
        gSprites[i].w = gOptBattleRects[i].w;
        gSprites[i].h = gOptBattleRects[i].h;
        gSprites[i].u = gOptBattleRects[i].u;
        gSprites[i].v = gOptBattleRects[i].v;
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
    for (i = 9; i < 12; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[9], 0, 0);
        gSprites[9].x = gOptBattleRects[i].x;
        gSprites[9].y = gOptBattleRects[i].y;
        gSprites[9].w = gOptBattleRects[i].w;
        gSprites[9].h = gOptBattleRects[i].h;
        gSprites[9].u = gOptBattleRects[i].u;
        gSprites[9].v = gOptBattleRects[i].v;
        gSprites[9].cy += 2;
        GsSortFastSprite(&gSprites[9], &gOt0[gActiveBuffer], 2);
    }
#endif
    if (gOptMenuPad & 0x10001000) {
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
    if (gOptMenuPad & 0x40004000) {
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
        GsSortFastSprite(&gSprites[C954_ROW - 2], &gOt0[gActiveBuffer], 1);
        gSprites[C954_ROW - 1].cy++;
        GsSortFastSprite(&gSprites[C954_ROW - 1], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0xA000) {
            gOptMenu.v[3] ^= 1;
            Snd_PlaySe(1);
        }
        if (gOptMenuKind == 1 || gOptMenuKind == 4) {
            gSprites[C954_ROW].cy++;
            GsSortFastSprite(&gSprites[C954_ROW], &gOt0[gActiveBuffer], 1);
            if (gOptMenuPad & 0xA0000000) {
                gOptMenu.v[4] ^= 1;
                Snd_PlaySe(1);
            }
        }
        break;
    case 1:
    case 2:
        gSprites[gOptMenu.v[2] + C954_ROW].cy++;
        GsSortFastSprite(&gSprites[gOptMenu.v[2] + C954_ROW], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0x80008000) {
            C954_V4(gOptMenu.v[2])--;
            C954_V4(gOptMenu.v[2]) &= 3;
            Snd_PlaySe(1);
        }
        if (gOptMenuPad & 0x20002000) {
            C954_V4(gOptMenu.v[2])++;
            C954_V4(gOptMenu.v[2]) &= 3;
            Snd_PlaySe(1);
        }
        break;
    case 3:
        gSprites[7].cy++;
        GsSortFastSprite(&gSprites[7], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0xA000A000) {
            gOptMenu.v[7] ^= 1;
            Snd_PlaySe(1);
        }
        break;
#ifndef VERSION_JP
    case 4:
        gSprites[8].cy++;
        GsSortFastSprite(&gSprites[8], &gOt0[gActiveBuffer], 1);
        if (gOptMenuPad & 0x400040) {
            Snd_PlaySe(1);
            gOptMenuResult = 1;
        }
        break;
#endif
    }
    for (i = 0; i < 5; i++) {
        Tex_SetSprite(gOptMenuTex, &gSprites[C954_SP], 0, 0);
        gSprites[C954_SP].x = gOptBattleValueRects[i][C954_V3(i)].x;
        gSprites[C954_SP].y = gOptBattleValueRects[i][0].y;
        gSprites[C954_SP].w = gOptBattleValueRects[i][C954_V3(i)].w;
        gSprites[C954_SP].h = gOptBattleValueRects[i][0].h;
        gSprites[C954_SP].u = gOptBattleValueRects[i][C954_V3(i)].u;
        gSprites[C954_SP].v = gOptBattleValueRects[i][C954_V3(i)].v;
        GsSortFastSprite(&gSprites[C954_SP], &gOt0[gActiveBuffer], 1);
    }
    {
    u8 t = gOptMenu.v[3] | (gOptMenu.v[4] << 4);
    gOptions.unk0[0] = t;
    }
    gOptions.unk0[1] = gOptMenu.v[5];
    gOptions.unk0[2] = gOptMenu.v[6];
    gOptions.unk0[3] = gOptMenu.v[7];
#ifdef VERSION_JP
    if (gOptMenuPad & 0x08000800) {
        Snd_PlaySe(4);
        gOptMenuResult = 1;
    }
    if (gOptMenuPad & 0x400040) {
#else
    if (gOptMenuPad & 0x100010) {
#endif
        gOptMenu.v[1] = 0x80000000;
        Snd_PlaySe(4);
    }
}

#include "dm.h"
#include "smooth.h"

void Lzss_Decode(void *src, void *dst, u8 *arg2);
void Tim_LoadAt(void *dst, PS1_PARAM(s16, s32) x, PS1_PARAM(s16, s32) y,
                PS1_PARAM(s16, s32) w, PS1_PARAM(s16, s32) h);
void DrawSync(s32);
void GsGetTimInfo(void *, GsIMAGE *);
void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32);
void OptMenu_Run(s32, s32, s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void GsSortSprite(GsSPRITE *, GsOT *, s32);

#ifdef VERSION_JP
/* JP (JP disc) loads one image with fixed coordinates, reads other
   button bits, does not set gPadCheckMode, and draws a shorter menu with no
   extra panels. */
void Title_Options(void) {
    s32 i;
    s32 sel;
    u8 *base;
    GsIMAGE image;

    SMOOTH_SCENE();
    if (gDmModeState.s.unk2 != 0) {
        base = PS1_ADDR(0x80160000);
        i = ((s32 *)(base + 0x54))[0];
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, 0x100, 0x280, 0x1C0);
        DrawSync(0);
        GsGetTimInfo(PS1_ADDR(0x80120004), &image);
        gTextures[0].mode = image.pmode;
        gTextures[0].x = 0x280;
        gTextures[0].y = 0x100;
        gTextures[0].cx = 0x280;
        gTextures[0].cy = 0x1C0;
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        gDebugXaIndex = 0;
        Snd_Unload(4);
        Snd_LoadBgm(0xB);
        gDmModeState.s.unk2 = 0;
    }
    switch (gDmSteps[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
        if (gFade.unk6 == 0) {
            gDmSteps[1]++;
        }
        break;
    case 2:
        gDmSteps[1]++;
    case 3:
        if (gPadPressed & 0x20) {
            if (gDmSteps[2] == 2) {
                Snd_PlaySe(1);
            }
            gDmSteps[1] = gDmSteps[2] * 2 + 10;
        } else if (gPadPressed & 0x40) {
            Snd_PlaySe(4);
            gDmSteps[1] = 14;
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gDmSteps[2] < 0) {
                gDmSteps[2] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++gDmSteps[2] >= 3) {
                gDmSteps[2] = 0;
            }
        }
        break;
    case 10:
        gOptions = gOptionSets[0];
        OptMenu_Run(0x80000000, 2, 0);
        gDmSteps[1]++;
    case 11:
        OptMenu_Run(1, 2, 0);
        if (gOptMenuResult == 1) {
            gOptionSets[0] = gOptions;
            gDmSteps[1] = 2;
        }
        break;
    case 12:
        gOptions = gOptionSets[1];
        OptMenu_Run(0x80000000, 1, 0);
        gDmSteps[1]++;
    case 13:
        OptMenu_Run(1, 1, 0);
        if (gOptMenuResult == 1) {
            gOptionSets[1] = gOptions;
            gDmSteps[1] = 2;
        }
        break;
    case 14:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 15:
        if (gFade.unk6 == 0) {
            gNowLoading = 1;
            gDmSteps[1]++;
        }
        break;
    default:
        gAttractSkip.returnToTitleMenu = 1;
        gMode.w = 0x10002;
        gDmModeState.w = 0;
        break;
    }
    if (gDmSteps[1] < 4) {
        for (i = 0; i < 3; i++) {
            sel = i == gDmSteps[2];
            if (i != 2) {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, gOptionsItemUvs[i].x, gOptionsItemUvs[i].y, 0x280, sel + 0x1C0);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            }
            Sprite_Set(2, 0, 0x280, 0x100, 0, 0x70, i * 0x30 + 0x40, 0x60, 0x10, gOptionsItemUvs[i].w, gOptionsItemUvs[i].h, 0x280, sel + 0x1C0);
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
        }
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}
#else
/* US 0x8009F658 (JOB/DM.X) */
void Title_Options(void) {
    s32 i;
    s32 sel;
    u8 *base;
    s32 k;
    GsIMAGE image;

    SMOOTH_SCENE();
    if (gDmModeState.s.unk2 != 0) {
        for (k = 0; k < 3; k++) {
            base = PS1_ADDR(0x80160000);
            i = ((s32 *)(base + 0x54))[k];
            Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
            Tim_LoadAt(PS1_ADDR(0x80120000), gOptionsPicturePlaces[k].x, gOptionsPicturePlaces[k].y, gOptionsPicturePlaces[k].w, gOptionsPicturePlaces[k].h);
            DrawSync(0);
            GsGetTimInfo(PS1_ADDR(0x80120004), &image);
            gTextures[k].mode = image.pmode;
            gTextures[k].x = gOptionsPicturePlaces[k].x;
            gTextures[k].y = gOptionsPicturePlaces[k].y;
            gTextures[k].cx = gOptionsPicturePlaces[k].w;
            gTextures[k].cy = gOptionsPicturePlaces[k].h;
        }
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        gDebugXaIndex = 0;
        Snd_Unload(4);
        Snd_LoadBgm(0xB);
        gDmModeState.s.unk2 = 0;
    }
    switch (gDmSteps[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
        if (gFade.unk6 == 0) {
            gDmSteps[1]++;
        }
        break;
    case 2:
        gPadCheckMode = 6;
        gDmSteps[1]++;
    case 3:
        if (gPadPressed & 0x40) {
            if (gDmSteps[2] == 2) {
                Snd_PlaySe(1);
            }
            gDmSteps[1] = gDmSteps[2] * 2 + 10;
        } else if (gPadPressed & 0x10) {
            Snd_PlaySe(4);
            gDmSteps[1] = 14;
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gDmSteps[2] < 0) {
                gDmSteps[2] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++gDmSteps[2] >= 3) {
                gDmSteps[2] = 0;
            }
        }
        break;
    case 10:
        gPadCheckMode = 6;
        gOptions = gOptionSets[0];
        OptMenu_Run(0x80000000, 2, 0);
        gDmSteps[1]++;
    case 11:
        OptMenu_Run(1, 2, 0);
        if (gOptMenuResult == 1) {
            gOptionSets[0] = gOptions;
            gDmSteps[1] = 2;
        }
        break;
    case 12:
        gPadCheckMode = 7;
        gOptions = gOptionSets[1];
        OptMenu_Run(0x80000000, 1, 0);
        gDmSteps[1]++;
    case 13:
        OptMenu_Run(1, 1, 0);
        if (gOptMenuResult == 1) {
            gOptionSets[1] = gOptions;
            gDmSteps[1] = 2;
        }
        break;
    case 14:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 15:
        if (gFade.unk6 == 0) {
            gNowLoading = 1;
            gDmSteps[1]++;
        }
        break;
    default:
        gAttractSkip.returnToTitleMenu = 1;
        gMode.w = 0x10002;
        gDmModeState.w = 0;
        break;
    }
    if (gDmSteps[1] < 4 || gDmSteps[1] >= 14) {
        for (i = 0; i < 3; i++) {
            sel = i == gDmSteps[2];
            if (i != 2) {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, gOptionsItemUvs[i].x, gOptionsItemUvs[i].y, 0x280, sel + 0x1FA);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x68, i * 0x30 + 0x40, 0x70, 0x10, gOptionsItemUvs[i].w, gOptionsItemUvs[i].h, 0x280, sel + 0x1FA);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            } else {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x84, 0xA0, 0x38, 0x10, gOptionsItemUvs[i].w, gOptionsItemUvs[i].h, 0x280, sel + 0x1FA);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            }
        }
        Sprite_Set(6, 0, 0x340, 0, 0, 0xE0, 0xAA, 0x38, 0x10, 0, 0xB0, 0x3A0, 0x1EB);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        Sprite_Set(6, 0, 0x340, 0, 0, 0xE0, 0xB8, 0x48, 0x28, 0x50, 0x98, 0x3A0, 0x1EB);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}
#endif

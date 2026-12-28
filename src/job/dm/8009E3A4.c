#include "dm.h"
#include "smooth.h"

void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Mem_Clear(void *, s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3);
void Snd_StopXa(void);
void Snd_PlaySe(s32);
void Card_ResetProbe(void);
s32 Card_Probe(s32);
void Snd_ApplyBgmVolume(void);
void Snd_ResumeBgm(s32);
void GsSortSprite(GsSPRITE *, GsOT *, s32);

/* JP (JP disc) draws the title in two parts, places some parts at other
   points, waits 960 frames, not 900, and has a gSave element of 0xD80
   bytes, not 0x1000. */
#ifdef VERSION_JP
#define FIGHTER_SIZE 0xD80
#define TITLE_WAIT 960
#define TITLE_Y0 0xA0
#define TITLE_V0 0x1E0
#define TITLE_Y1 0xB8
#else
#define FIGHTER_SIZE 0x1000
#define TITLE_WAIT 900
#define TITLE_Y0 0x98
#define TITLE_V0 0x1EA
#define TITLE_Y1 0xB0
#endif

/* US 0x8009E3A4 (JOB/DM.X) */
void Title_Run(void) {
    s32 r;
    s32 t;
    s32 c;

    SMOOTH_SCENE();
    if (gDmModeState.s.unk2 != 0) {
        for (r = 9; r >= 0; r--) {
            gDmVars[r] = 0;
        }
        for (r = 3; r >= 0; r--) {
            gDmSteps[r] = 0;
        }
        gNowLoading = 0;
#ifdef VERSION_JP
        Sprite_Set(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        Sprite_Set(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
#else
        Sprite_Set(8, 1, 0x240, 0, 0x51000000, 0x20, 0x50, 0x100, 0x28, 0, 0, 0x2C0, 0x1F7);
#endif
        Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        gTitleItem[0] = 0;
        gTitleItem[1] = 1;
        gTitleItem[2] = 1;
        Mem_Clear(&gSave[0], FIGHTER_SIZE);
        Mem_Clear(&gSave[1], FIGHTER_SIZE);
        Fade_Start(0x10000, 0x20, 0x60000000, 3);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        Snd_StopXa();
        gAttractSkip.attractSkip = 0;
        gAttractSkip.returnToTitleMenu = 0;
#ifndef VERSION_JP
        /* JP does not clear gPadCheckMode. */
        gPadCheckMode = 0;
#endif
        gDmModeState.s.unk2 = 0;
    }
    switch (gDmSteps[1]) {
    case 0:
        gDmVars[0] = 0;
        gDmSteps[1]++;
    case 1:
        gDmVars[0]++;
        if (gPadPressed & 0x800) {
            Snd_PlaySe(1);
            gDmSteps[1]++;
        } else if (gDmVars[0] >= TITLE_WAIT) {
            gDmSteps[1] = 6;
        }
        break;
    case 2:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Card_ResetProbe();
        gDmSteps[1]++;
    case 3:
        r = Card_Probe(0);
        if (gFade.unk6 == 0 && r != 0) {
            if (r == 4) {
                gTitleItem[2] = 0;
            } else {
                gTitleItem[2] = 1;
            }
            gDmSteps[1] = 100;
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 7:
        if (gFade.unk6 == 0) {
            gAttractToggle = (gAttractToggle + 1) & 1;
            if (gAttractToggle == 0) {
                gNowLoading = 1;
                gDmModeState.w = 0x10002;
                Snd_ApplyBgmVolume();
                Snd_ResumeBgm(0);
            } else {
                gNowLoading = 1;
                gDmModeState.w = 0x10003;
            }
        }
        break;
    default:
        gDmModeState.w = 0x10007;
        break;
    }
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x74, TITLE_Y0, 0x58, 0x18, 0, 0x80, 0x3A0, TITLE_V0);
    t = (gFrameCount * 8) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    gSprites[6].r = c;
    gSprites[6].g = c;
    gSprites[6].b = c;
    SMOOTH_PULSE(26, 0);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    Sprite_Set(6, 0, 0x340, 0xC0, 0, 0x50, TITLE_Y1, 0xA0, 0x18, 0, 0xC0, 0x3B0, 0x1EF);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
#ifdef VERSION_JP
    GsSortSprite(&gSprites[7], &gOt3[gActiveBuffer], 1);
#endif
    t = (gFrameCount * 4) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    gSprites[8].r = c;
    gSprites[8].g = c;
    gSprites[8].b = c;
    SMOOTH_PULSE(27, 0);
    GsSortSprite(&gSprites[8], &gOt3[gActiveBuffer], 1);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}

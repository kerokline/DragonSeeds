#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

extern s16 D_8008A952;
extern s32 gDmModeState;
extern s32 gDmVars[];
extern s32 gDmSteps[];
extern s32 gDmStep;
extern u8 gNowLoading;
extern s32 gTitleItem[];
extern s32 D_80092140;
extern u8 gSave[];
extern s32 gAttractSkip[];
extern u8 gAttractToggle;
extern s32 gPadCheckMode;
extern s32 gPadPressed;
extern s16 D_8008A756;
extern s32 gFrameCount;
extern Sprite gSprites[];
extern s16 D_800972FC;
extern S20 gOt2[];
extern S20 gOt3[];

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
void func_80035610(Sprite *, S20 *, s32);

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

    if (D_8008A952 != 0) {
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
        Mem_Clear(gSave, FIGHTER_SIZE);
        Mem_Clear(gSave + FIGHTER_SIZE, FIGHTER_SIZE);
        Fade_Start(0x10000, 0x20, 0x60000000, 3);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        Snd_StopXa();
        gAttractSkip[0] = 0;
        gAttractSkip[1] = 0;
#ifndef VERSION_JP
        /* JP does not clear gPadCheckMode. */
        gPadCheckMode = 0;
#endif
        D_8008A952 = 0;
    }
    switch (gDmStep) {
    case 0:
        gDmVars[0] = 0;
        gDmSteps[1]++;
    case 1:
        gDmVars[0]++;
        if (gPadPressed & 0x800) {
            Snd_PlaySe(1);
            gDmSteps[1]++;
        } else if (gDmVars[0] >= TITLE_WAIT) {
            gDmStep = 6;
        }
        break;
    case 2:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Card_ResetProbe();
        gDmSteps[1]++;
    case 3:
        r = Card_Probe(0);
        if (D_8008A756 == 0 && r != 0) {
            if (r == 4) {
                D_80092140 = 0;
            } else {
                D_80092140 = 1;
            }
            gDmStep = 100;
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 7:
        if (D_8008A756 == 0) {
            gAttractToggle = (gAttractToggle + 1) & 1;
            if (gAttractToggle == 0) {
                gNowLoading = 1;
                gDmModeState = 0x10002;
                Snd_ApplyBgmVolume();
                Snd_ResumeBgm(0);
            } else {
                gNowLoading = 1;
                gDmModeState = 0x10003;
            }
        }
        break;
    default:
        gDmModeState = 0x10007;
        break;
    }
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x74, TITLE_Y0, 0x58, 0x18, 0, 0x80, 0x3A0, TITLE_V0);
    t = (gFrameCount * 8) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    gSprites[6].unk14 = c;
    gSprites[6].unk15 = c;
    gSprites[6].unk16 = c;
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(6, 0, 0x340, 0xC0, 0, 0x50, TITLE_Y1, 0xA0, 0x18, 0, 0xC0, 0x3B0, 0x1EF);
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
#ifdef VERSION_JP
    func_80035610(&gSprites[7], &gOt3[D_800972FC], 1);
#endif
    t = (gFrameCount * 4) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    gSprites[8].unk14 = c;
    gSprites[8].unk15 = c;
    gSprites[8].unk16 = c;
    func_80035610(&gSprites[8], &gOt3[D_800972FC], 1);
    func_80035610(&gSprites[9], &gOt3[D_800972FC], 1);
}

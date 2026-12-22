#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct {
    s16 unk0;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Slot;

typedef struct {
    u8 pad0[0x24];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

#ifdef VERSION_JP
/* JP (JP disc) has 4-byte entries here, not 8. */
typedef struct {
    u8 unk0[4];
} S8;

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

extern Mode gDmModeState;
#else
typedef struct {
    u8 unk0[8];
} S8;

extern s16 D_8008A952;
extern s32 gDmModeState;
#endif
extern s32 gPadCheckMode;
extern s32 gDmSteps[];
extern s32 gDmStep;
extern s32 gDmSubStep;
extern s32 D_800C2588;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_8008A756;
extern u8 gNowLoading;
extern s32 gMode;
extern s32 gReturnToTitleMenu;
extern s32 gOptMenuResult;
extern S8 gOptionSets[];
extern S8 gOptions;
extern Rect16 D_800AFEFC[];
extern Rect16 D_800AFEE4[];
extern Slot gTextures[];
extern Sprite D_800921B8;
extern Sprite D_80092248;
extern Sprite D_800922B4;
extern s16 D_800972FC;
extern S20 gOt2[];
extern S20 gOt3[];

void Lzss_Decode(s32 src, s32 dst, s32 arg2);
void Tim_LoadAt(s32 dst, s16 x, s16 y, s16 w, s16 h);
void func_80046C6C(s32);
void func_80037CF0(s32, void *);
void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32);
void OptMenu_Run(s32, s32, s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(Sprite *, S20 *, s32);

#ifdef VERSION_JP
/* JP (JP disc) loads one image with fixed coordinates, reads other
   button bits, does not set gPadCheckMode, and draws a shorter menu with no
   extra panels. */
void Title_Options(void) {
    s32 i;
    s32 sel;
    u8 *base;
    s16 info[16];

    if (gDmModeState.unk2 != 0) {
        base = (u8 *)0x80160000;
        i = ((s32 *)(base + 0x54))[0];
        Lzss_Decode(i + (s32)base, 0x80120000, 0);
        Tim_LoadAt(0x80120000, 0x280, 0x100, 0x280, 0x1C0);
        func_80046C6C(0);
        func_80037CF0(0x80120004, info);
        gTextures[0].unk0 = info[0];
        gTextures[0].x = 0x280;
        gTextures[0].y = 0x100;
        gTextures[0].w = 0x280;
        gTextures[0].h = 0x1C0;
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        D_800C2588 = 0;
        Snd_Unload(4);
        Snd_LoadBgm(0xB);
        gDmModeState.unk2 = 0;
    }
    switch (gDmStep) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
        if (D_8008A756 == 0) {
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
            gDmStep = 14;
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
            gDmStep = 2;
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
            gDmStep = 2;
        }
        break;
    case 14:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 15:
        if (D_8008A756 == 0) {
            gNowLoading = 1;
            gDmSteps[1]++;
        }
        break;
    default:
        gReturnToTitleMenu = 1;
        gMode = 0x10002;
        *(s32 *)&gDmModeState = 0;
        break;
    }
    if (gDmSteps[1] < 4) {
        for (i = 0; i < 3; i++) {
            sel = i == gDmSteps[2];
            if (i != 2) {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, D_800AFEE4[i].x, D_800AFEE4[i].y, 0x280, sel + 0x1C0);
                func_80035610(&D_800921B8, &gOt2[D_800972FC], 0);
            }
            Sprite_Set(2, 0, 0x280, 0x100, 0, 0x70, i * 0x30 + 0x40, 0x60, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1C0);
            func_80035610(&D_800921B8, &gOt2[D_800972FC], 0);
        }
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_800922B4, &gOt3[D_800972FC], 1);
}
#else
/* US 0x8009F658 (JOB/DM.X) */
void Title_Options(void) {
    s32 i;
    s32 sel;
    u8 *base;
    s32 k;
    s16 info[16];

    if (D_8008A952 != 0) {
        k = 0;
        base = (u8 *)0x80160000;
        for (; k < 3; k++) {
            i = ((s32 *)(base + 0x54))[k];
            Lzss_Decode(i + (s32)base, 0x80120000, 0);
            Tim_LoadAt(0x80120000, D_800AFEFC[k].x, D_800AFEFC[k].y, D_800AFEFC[k].w, D_800AFEFC[k].h);
            func_80046C6C(0);
            func_80037CF0(0x80120004, info);
            gTextures[k].unk0 = info[0];
            gTextures[k].x = D_800AFEFC[k].x;
            gTextures[k].y = D_800AFEFC[k].y;
            gTextures[k].w = D_800AFEFC[k].w;
            gTextures[k].h = D_800AFEFC[k].h;
        }
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        D_800C2588 = 0;
        Snd_Unload(4);
        Snd_LoadBgm(0xB);
        D_8008A952 = 0;
    }
    switch (gDmStep) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
        if (D_8008A756 == 0) {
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
            gDmStep = 14;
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
            gDmStep = 2;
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
            gDmStep = 2;
        }
        break;
    case 14:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 15:
        if (D_8008A756 == 0) {
            gNowLoading = 1;
            gDmSteps[1]++;
        }
        break;
    default:
        gReturnToTitleMenu = 1;
        gMode = 0x10002;
        gDmModeState = 0;
        break;
    }
    if (gDmStep < 4 || gDmStep >= 14) {
        for (i = 0; i < 3; i++) {
            sel = i == gDmSubStep;
            if (i != 2) {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, D_800AFEE4[i].x, D_800AFEE4[i].y, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &gOt2[D_800972FC], 0);
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x68, i * 0x30 + 0x40, 0x70, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &gOt2[D_800972FC], 0);
            } else {
                Sprite_Set(2, 0, 0x280, 0x100, 0, 0x84, 0xA0, 0x38, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &gOt2[D_800972FC], 0);
            }
        }
        Sprite_Set(6, 0, 0x340, 0, 0, 0xE0, 0xAA, 0x38, 0x10, 0, 0xB0, 0x3A0, 0x1EB);
        func_80035610(&D_80092248, &gOt2[D_800972FC], 0);
        Sprite_Set(6, 0, 0x340, 0, 0, 0xE0, 0xB8, 0x48, 0x28, 0x50, 0x98, 0x3A0, 0x1EB);
        func_80035610(&D_80092248, &gOt2[D_800972FC], 0);
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_800922B4, &gOt3[D_800972FC], 1);
}
#endif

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

/* The JP entries of gOptionSets are 4 bytes. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0[4];
} S8;
#else
typedef struct {
    u8 unk0[8];
} S8;
#endif

extern s16 D_8008A952;
extern s32 gDmModeState;
extern s32 gPadCheckMode;
extern s32 gDmVars[];
extern s32 gDmSteps[];
extern s32 gDmStep;
extern s32 gTitleGlowFrame;
extern s32 gTitleCancelled;
extern s32 gTitleItem[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_8008A756;
#ifdef VERSION_JP
extern u8 gTitleItemGrid[][3];
#else
extern u8 gTitleItemGrid[];
#endif
extern u8 gTitleItemRects[];
extern u8 gNowLoading;
extern s32 gMode;
extern s32 D_800AFCAC;
extern s32 D_800AFCB0;
extern s32 D_800AFCB4;
extern S8 gOptionSets[];
extern S8 gOptions;
extern Sprite gSprites[];
extern Sprite D_80092248;
extern s16 D_800972FC;
extern S20 gOt2[];
extern S20 gOt3[];

void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3);
void Snd_StopXa(void);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopBgm(s32);
void Snd_PlaySe(s32);
void Title_DrawItemFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x8009E908 (JOB/DM.X) */
#ifdef VERSION_JP
/* JP 0x8009CFF4: an older menu. It has no gTitleCancelled and no gPadCheckMode,
   eight choices, and a third fixed box that is drawn from the table. */
void Title_Menu(void) {
    s32 i;
    s32 sel;
    u8 *p;
    Sprite *spr;

    if (D_8008A952 != 0) {
        for (i = 9; i >= 0; i--) {
            gDmVars[i] = 0;
        }
        for (i = 3; i >= 0; i--) {
            gDmSteps[i] = 0;
        }
        Sprite_Set(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        Sprite_Set(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
        Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        Snd_StopXa();
        D_8008A952 = 0;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    switch (gDmStep) {
    case 0:
        gDmVars[0] = gTitleItem[1];
        gDmVars[1] = gTitleItem[2];
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
        goto wait;
    case 2:
        gDmSteps[1]++;
    case 3:
        if (gPadPressed & 0x820) {
            Snd_StopBgm(0);
            Snd_PlaySe(1);
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gDmSteps[1]++;
        } else if ((gPadRepeat & 0x8000) && gDmVars[0] > 0) {
            Snd_PlaySe(0);
            gDmVars[0]--;
        } else if ((gPadRepeat & 0x2000) && gDmVars[0] < 2) {
            Snd_PlaySe(0);
            gDmVars[0]++;
        } else if (gPadRepeat & 0x1000) {
            sel = gTitleItemGrid[gDmVars[1]][gDmVars[0]];
            if (sel == 2 || sel == 3) {
                Snd_PlaySe(0);
                gDmVars[0] = 1;
                gDmVars[1] = 1;
            } else if (gDmVars[1] > 0) {
                Snd_PlaySe(0);
                gDmVars[1]--;
            }
        } else if (gPadRepeat & 0x4000) {
            sel = gTitleItemGrid[gDmVars[1]][gDmVars[0]];
            if (sel == 2 || sel == 3) {
                Snd_PlaySe(0);
                gDmVars[0] = 1;
                gDmVars[1] = 2;
            } else if (gDmVars[1] < 3) {
                Snd_PlaySe(0);
                gDmVars[1]++;
            }
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
    case 5:
    wait:
        if (D_8008A756 == 0) {
            gDmSteps[1]++;
        }
        break;
    default:
        sel = gTitleItemGrid[gDmVars[1]][gDmVars[0]];
        gTitleItem[1] = gDmVars[0];
        gTitleItem[2] = gDmVars[1];
        gTitleItem[0] = sel;
        switch (sel) {
        case 0:
            gDmModeState = 0x10008;
            break;
        case 1:
            gDmModeState = 0x10009;
            break;
        case 2:
            gOptions = gOptionSets[1];
            gNowLoading = 1;
            gMode = D_800AFCAC;
            break;
        case 3:
            gOptions = gOptionSets[1];
            gNowLoading = 1;
            gMode = D_800AFCB0;
            break;
        case 4:
            gNowLoading = 1;
            gMode = D_800AFCB4;
            break;
        case 5:
            gDmModeState = 0x1000A;
            break;
        case 6:
            gDmModeState = 0x1000D;
            break;
        case 7:
            gDmModeState = 0x1000B;
            break;
        default:
            gDmModeState = 0x1000C;
            break;
        }
        break;
    }
    i = 0;
    spr = gSprites;
    p = gTitleItemRects;
    sel = gTitleItemGrid[gDmVars[1]][gDmVars[0]];
loop:
    if (i == sel) {
        Title_DrawItemFrame(1, p[0], p[1], p[6]);
    } else {
        Title_DrawItemFrame(0, p[0], p[1], p[6]);
    }
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, p[0], p[1], p[2], p[3], p[4], p[5], 0x3A0, 0x1E0);
    if (i == sel) {
        spr[6].unk16 = 0xA0;
        spr[6].unk15 = 0xA0;
        spr[6].unk14 = 0xA0;
    } else {
        spr[6].unk16 = 0x30;
        spr[6].unk15 = 0x30;
        spr[6].unk14 = 0x30;
    }
    func_80035610(&D_80092248, &gOt2[D_800972FC], 0);
    /* REFACTOR(count): two steps give p one more reference, so it outranks i in global allocation */
    p += 4;
    p += 4;
    i++;
    if (i < 6) {
        goto loop;
    }
    Sprite_Set(6, 0, 0x340, 0, 0, gTitleItemRects[0x20], gTitleItemRects[0x21], gTitleItemRects[0x22], gTitleItemRects[0x23], gTitleItemRects[0x24], gTitleItemRects[0x25], 0x3A0, 0x1E0);
    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(6, 0, 0x340, 0, 0, gTitleItemRects[0x28], gTitleItemRects[0x29], gTitleItemRects[0x2A], gTitleItemRects[0x2B], gTitleItemRects[0x2C], gTitleItemRects[0x2D], 0x3A0, 0x1E0);
    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Title_DrawItemFrame(0, gTitleItemRects[0x30], gTitleItemRects[0x31], gTitleItemRects[0x36]);
    Sprite_Set(6, 0, 0x340, 0, 0, gTitleItemRects[0x30], gTitleItemRects[0x31], gTitleItemRects[0x32], gTitleItemRects[0x33], gTitleItemRects[0x34], gTitleItemRects[0x35], 0x3A0, 0x1E0);
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    func_80035610(&gSprites[9], &gOt3[D_800972FC], 1);
}
#else
void Title_Menu(void) {
    s32 i;
    s32 sel;
    u8 *p;
    Sprite *spr;
    s32 c;

    if (D_8008A952 != 0) {
        for (i = 9; i >= 0; i--) {
            gDmVars[i] = 0;
        }
        for (i = 3; i >= 0; i--) {
            gDmSteps[i] = 0;
        }
        Sprite_Set(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        Sprite_Set(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
        Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        Snd_StopXa();
        gTitleCancelled = 0;
        gPadCheckMode = 5;
        D_8008A952 = 0;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    switch (gDmStep) {
    case 0:
        gDmVars[0] = gTitleItem[1];
        gDmVars[1] = gTitleItem[2];
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
        goto wait;
    case 2:
        gDmSteps[1]++;
    case 3:
        if (gPadPressed & 0x840) {
            Snd_StopBgm(0);
            Snd_PlaySe(1);
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gTitleCancelled = 0;
            gDmSteps[1]++;
        } else if (gPadPressed & 0x10) {
            gTitleCancelled = 1;
            gDmSteps[1]++;
        } else if ((gPadRepeat & 0x8000) && gDmVars[0] > 0) {
            Snd_PlaySe(0);
            gDmVars[0]--;
        } else if ((gPadRepeat & 0x2000) && gDmVars[0] < 2) {
            Snd_PlaySe(0);
            gDmVars[0]++;
        } else if (gPadRepeat & 0x1000) {
            sel = gTitleItemGrid[gDmVars[0] + gDmVars[1] * 3];
            if (sel == 2 || sel == 3) {
                Snd_PlaySe(0);
                gDmVars[0] = 1;
                gDmVars[1] = 1;
            } else if (gDmVars[1] > 0) {
                Snd_PlaySe(0);
                gDmVars[1]--;
            }
        } else if (gPadRepeat & 0x4000) {
            sel = gTitleItemGrid[gDmVars[0] + gDmVars[1] * 3];
            if (sel == 2 || sel == 3) {
                Snd_PlaySe(0);
                gDmVars[0] = 1;
                gDmVars[1] = 2;
            } else if (gDmVars[1] < 3) {
                Snd_PlaySe(0);
                gDmVars[1]++;
            }
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 1:
    case 5:
    wait:
        if (D_8008A756 == 0) {
            gDmSteps[1]++;
        }
        break;
    default:
        sel = 100;
        if (gTitleCancelled == 0) {
            sel = gTitleItemGrid[gDmVars[0] + gDmVars[1] * 3];
            gTitleItem[1] = gDmVars[0];
            gTitleItem[2] = gDmVars[1];
            gTitleItem[0] = sel;
        }
        switch (sel) {
        case 0:
            gPadCheckMode = 1;
            gDmModeState = 0x10008;
            break;
        case 1:
            gPadCheckMode = 1;
            gDmModeState = 0x10009;
            break;
        case 2:
            gPadCheckMode = 2;
            gOptions = gOptionSets[1];
            gNowLoading = 1;
            gMode = D_800AFCAC;
            break;
        case 3:
            gPadCheckMode = 3;
            gOptions = gOptionSets[1];
            gNowLoading = 1;
            gMode = D_800AFCB0;
            break;
        case 4:
            gPadCheckMode = 4;
            gNowLoading = 1;
            gMode = D_800AFCB4;
            break;
        case 5:
            gPadCheckMode = 6;
            gDmModeState = 0x1000A;
            break;
        case 6:
            gPadCheckMode = 0;
            gDmModeState = 0x1000D;
            break;
        case 7:
            gPadCheckMode = 0;
            gDmModeState = 0x1000B;
            break;
        case 8:
            gPadCheckMode = 0;
            gDmModeState = 0x1000C;
            break;
        default:
            gPadCheckMode = 0;
            gDmModeState = 0x10006;
            break;
        }
        break;
    }
    i = 0;
    spr = gSprites;
    p = gTitleItemRects;
    sel = gTitleItemGrid[gDmVars[0] + gDmVars[1] * 3];
loop:
    if (i == sel) {
        Title_DrawItemFrame(1, p[0], p[1], p[6]);
    } else {
        Title_DrawItemFrame(0, p[0], p[1], p[6]);
    }
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, p[0], p[1], p[2], p[3], p[4], p[5], 0x3A0, 0x1E0);
    if (i == sel) {
        spr[6].unk16 = 0xA0;
        spr[6].unk15 = 0xA0;
        spr[6].unk14 = 0xA0;
    } else {
        spr[6].unk16 = 0x30;
        spr[6].unk15 = 0x30;
        spr[6].unk14 = 0x30;
    }
    func_80035610(&D_80092248, &gOt2[D_800972FC], 0);
    /* REFACTOR(count): two steps give p one more reference, so it outranks i in global allocation */
    p += 4;
    p += 4;
    i++;
    if (i < 6) {
        goto loop;
    }
    Sprite_Set(6, 0, 0x340, 0, 0, gTitleItemRects[0x20], gTitleItemRects[0x21], gTitleItemRects[0x22], gTitleItemRects[0x23], gTitleItemRects[0x24], gTitleItemRects[0x25], 0x3A0, 0x1E0);
    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(6, 0, 0x340, 0, 0, gTitleItemRects[0x28], gTitleItemRects[0x29], gTitleItemRects[0x2A], gTitleItemRects[0x2B], gTitleItemRects[0x2C], gTitleItemRects[0x2D], 0x3A0, 0x1E0);
    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(6, 0, 0x340, 0, 0, 0x28, 0xD0, 0x38, 0x10, 0, 0xB0, 0x3A0, 0x1EB);
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(6, 0, 0x340, 0, 0, 0xE0, 0xB8, 0x48, 0x28, 0x50, 0x98, 0x3A0, 0x1EB);
    func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
    func_80035610(&gSprites[9], &gOt3[D_800972FC], 1);
}
#endif

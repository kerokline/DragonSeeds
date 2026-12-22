#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
s32 Menu_OpenScale(s32 arg0, s32 arg1);

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkA778;

extern UnkA778 D_8008A778;
extern Unk24 gSprites[];
extern Unk24 D_80092290[];
extern s32 gSceneState[];
extern s32 gSceneStep;
extern s32 D_8010D200;
extern s32 D_8010D230[];
extern s32 gPadPaused;
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s16 D_8008A756;
extern s16 D_800972FC;
extern u8 gOt0[][20];
extern u8 gOt2[][20];
extern u8 D_800E4E88[][4];

/* US 0x800A2C80 */
void Home_Run(void) {
    s32 i;

    if (D_8008A778.unk2 != 0) {
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        gSprites[9].unk16 = 0x80;
        gSprites[9].unk15 = 0x80;
        gSprites[9].unk14 = 0x80;
        gSprites[8].unk16 = 0x80;
        gSprites[8].unk15 = 0x80;
        gSprites[8].unk14 = 0x80;
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8008A778.unk2 = 0;
        gSceneState[1] = 0;
        gSceneState[3] = 0;
    }
    switch (gSceneState[1]) {
    case 0:
        gSceneState[1] = 1;
    case 1:
        switch (gSceneState[3]) {
        case 0:
            gSprites[2].unk1A = 8;
            gSprites[2].unk18 = 0;
            gSprites[2].unk1E = 0;
            gSprites[3].unk18 = 0;
            gSprites[3].unk1A = 0xC;
            gSprites[3].unk1E = 0;
            D_8010D230[0] = 0;
            D_8010D230[1] = 0;
            gSceneState[3] = 1;
        case 1:
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_8010D230[0]++;
            }
            if (D_8010D230[0] >= 0x10) {
                gSceneState[3]++;
            }
            break;
        case 2:
            D_8010D230[0] = 0x14;
            D_8010D230[1] = 1;
            gSceneState[3] = 3;
        case 3:
#ifndef VERSION_JP
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0xF0, 0xB0, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
            func_80035610(&gSprites[1], gOt0[D_800972FC], 2);
#endif
            if (gPadRepeat & 0x1000) {
                if (gSceneState[2] > 0) {
                    gSceneState[2]--;
                } else {
                    gSceneState[2] = 6;
                }
                Snd_PlaySe(0);
            } else if (gPadRepeat & 0x4000) {
                if (gSceneState[2] >= 6) {
                    gSceneState[2] = 0;
                } else {
                    gSceneState[2]++;
                }
                Snd_PlaySe(0);
            }
            if (gPadPressed & SM_PAD_OK) {
                if (gSceneState[2] != 6) {
                    Snd_PlaySe(1);
                    *(s32 *)&D_8008A778 = gSceneState[2] + 0x10003;
                } else {
                    Snd_PlaySe(1);
                    gSceneState[1] = 2;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gSceneStep = 2;
            }
            break;
        }
        break;
    case 2:
        D_8010D230[0] = 0x14;
        D_8010D230[1] = 1;
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gSceneState[1]++;
    case 3:
        if (D_8008A756 == 0) {
            gSceneState[1]++;
        }
        break;
    default:
        *(s32 *)&D_8008A778 = 0x10001;
        break;
    }
    for (i = 0; i < 7; i++) {
        gSprites[2].unk1E = gSprites[3].unk1E = Menu_OpenScale(D_8010D230[0], i);
        gSprites[2].unkE = D_800E4E88[i][0];
        gSprites[2].unkF = D_800E4E88[i][2];
        gSprites[2].unk4 = -0x8C;
        gSprites[2].unk6 = i * 0x18 - 0x54;
        func_80035610(&gSprites[2], gOt2[D_800972FC], 0);
        if (D_8010D200 == i && D_8010D230[1] != 0) {
            gSprites[3].unk12 = 0x1E7;
        } else {
            gSprites[3].unk12 = 0x1E6;
        }
        gSprites[3].unk6 = i * 0x18 - 0x54;
        gSprites[3].unk4 = -0x90;
        func_80035610(&gSprites[3], gOt2[D_800972FC], 0);
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], gOt2[D_800972FC], 0);
    }
}

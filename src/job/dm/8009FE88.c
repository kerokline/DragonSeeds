#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Voice;

typedef struct {
    u8 pad0[0x24];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

extern Mode gDmModeState;
extern s32 gDmVars[];
extern s32 gDmSteps[];
extern s32 gDmStep;
extern s32 gDmSubStep;
extern s32 D_800C2588;
extern s16 D_800AFF64[];
extern Pair D_800AFF14[];
extern s16 gModelRots[];
extern Voice gModelCoords;
extern s32 gPad2Held;
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s16 D_8008A756;
extern s16 D_800AFF74[][5];
extern s16 D_800AFFC4[][5];
extern s32 gReturnToTitleMenu;
extern s32 gMode;
extern s32 D_800AFE30[];
extern char D_8009D900[];
extern char D_8009D908[];
extern char D_8009D910[];
extern char D_8009D918[];
extern char D_8009D920[];
extern s32 D_800922E0;
extern s32 D_80092060;
extern s32 D_80091DF0;
extern s32 gXaDone;
extern Sprite D_800922B4;
extern s16 D_800972FC;
extern S20 gOt3[];

void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32, s32, s32);
void Model_InitCoords(void);
void Model_LinkObjects(s32, s32, s32);
void Model_SetAnim(s32 i, s32 j);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Model_Draw(s32 i, s32 hold);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlayXa(s32);
void func_80046524(char *, ...);
void Snd_UpdateXa(void);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x8009FE88 (JOB/DM.X) */
void Debug_ViewModels(void) {
    s32 i;

    if (gDmModeState.unk2 != 0) {
        gDmVars[0] = 0;
        gDmVars[1] = 0;
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        gDmModeState.unk2 = 0;
    }
    switch (gDmStep) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
        goto wait;
    case 2:
        gDmSteps[2] = 0;
        gDmSteps[1]++;
    case 3:
        switch (gDmSteps[2]) {
        case 0:
            Gfx_InitView();
            Model_LoadDragon(0, D_800AFF64[gDmVars[0]] + D_800AFF14[gDmVars[1]].unk0, D_800AFF14[gDmVars[1]].unk2);
            Model_LoadGearFiles();
            Model_UnpackGear(0, 0, 0);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gDmVars[2] = 0;
            gModelRots[0] = -0x20;
            gModelRots[1] = 0x850;
            gModelRots[2] = 0x800;
            gModelCoords.unk18 = 0;
            gModelCoords.unk1C = 0x240;
            gModelCoords.unk20 = 0x1800;
            gDmSteps[2]++;
        case 1:
            if (gPad2Held & 0x20) {
                gModelRots[1] += 0x10;
            }
            if (gPad2Held & 0x80) {
                gModelRots[1] -= 0x10;
            }
            if (gPad2Held & 0x40) {
                gModelRots[0] += 8;
            }
            if (gPad2Held & 0x10) {
                gModelRots[0] -= 8;
            }
            if (gPad2Held & 0x8) {
                gModelRots[2] += 8;
            }
            if (gPad2Held & 0x2) {
                gModelRots[2] -= 8;
            }
            if (gPad2Held & 0x2000) {
                gModelCoords.unk18 += 0x10;
            }
            if (gPad2Held & 0x8000) {
                gModelCoords.unk18 -= 0x10;
            }
            if (gPad2Held & 0x4000) {
                gModelCoords.unk1C += 0x10;
            }
            if (gPad2Held & 0x1000) {
                gModelCoords.unk1C -= 0x10;
            }
            if (gPad2Held & 0x4) {
                gModelCoords.unk20 += 0x40;
            }
            if (gPad2Held & 0x1) {
                gModelCoords.unk20 -= 0x40;
            }
            if (gPadRepeat & 0x1000) {
                if (--gDmVars[0] < 0) {
                    gDmVars[0] = 7;
                }
            }
            if (gPadRepeat & 0x4000) {
                if (++gDmVars[0] >= 8) {
                    gDmVars[0] = 0;
                }
            }
            if (gPadRepeat & 0x8000) {
                if (--gDmVars[1] < 0) {
                    gDmVars[1] = 0x13;
                }
            }
            if (gPadRepeat & 0x2000) {
                if (++gDmVars[1] >= 0x14) {
                    gDmVars[1] = 0;
                }
            }
            if (gPadRepeat & 0x10) {
                if (++gDmVars[2] >= 0xC) {
                    gDmVars[2] = 0;
                }
                Model_SetAnim(0, gDmVars[2]);
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            for (i = 0; i < 5; i++) {
                Text_DrawGlyph(D_800AFF74[gDmVars[0]][i], i * 12 + 0xA0, 0x10, 3);
            }
            if (D_800AFF14[gDmVars[1]].unk0 == 0) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x40, 0x40, 0, 0, 0x1000, 0x1000, 0);
            }
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(D_800AFFC4[gDmVars[1]][i], i * 12 + 0xA0, 0x20, 3);
            }
            Model_Draw(0, 0);
            if (gPadPressed & 0x20) {
                gDmSubStep = 0;
            } else if (gPadPressed & 0x40) {
                gDmSteps[2]++;
            }
            break;
        default:
            gDmSteps[1]++;
            break;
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
        gReturnToTitleMenu = 1;
        gMode = 0x10002;
        *(s32 *)&gDmModeState = 0;
        break;
    }
    if (gPadPressed & 8) {
        Snd_PlayXa(D_800AFE30[D_800C2588]);
        if (++D_800C2588 >= 0x2D) {
            D_800C2588 = 0;
        }
    }
    if (gPadPressed & 4) {
        Snd_PlayXa(D_800AFE30[D_800C2588]);
        if (--D_800C2588 < 0) {
            D_800C2588 = 0x2C;
        }
    }
    if (gPadPressed & 2) {
        Snd_PlayXa(D_800AFE30[D_800C2588]);
    }
    func_80046524(D_8009D900, D_800C2588);
    Snd_UpdateXa();
    func_80046524(D_8009D908, D_800922E0);
    func_80046524(D_8009D910, D_80092060);
    func_80046524(D_8009D918, D_80091DF0);
    func_80046524(D_8009D920, gXaDone);
    func_80035610(&D_800922B4, &gOt3[D_800972FC], 1);
}

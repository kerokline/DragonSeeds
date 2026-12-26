#include "dm.h"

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
void FntPrint(char *, ...);
void Snd_UpdateXa(void);
void GsSortSprite(GsSPRITE *, GsOT *, s32);

/* US 0x8009FE88 (JOB/DM.X) */
void Debug_ViewModels(void) {
    s32 i;

    if (gDmModeState.s.unk2 != 0) {
        gDmVars[0] = 0;
        gDmVars[1] = 0;
        gDmSteps[1] = 0;
        gDmSteps[2] = 0;
        gDmModeState.s.unk2 = 0;
    }
    switch (gDmSteps[1]) {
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
            Model_LoadDragon(0, gDebugSpecies[gDmVars[0]] + gDebugForms[gDmVars[1]].unk0, gDebugForms[gDmVars[1]].unk2);
            Model_LoadGearFiles();
            Model_UnpackGear(0, 0, 0);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gDmVars[2] = 0;
            gModelRots[0].vx = -0x20;
            gModelRots[0].vy = 0x850;
            gModelRots[0].vz = 0x800;
            gModelCoords[0].coord.t[0] = 0;
            gModelCoords[0].coord.t[1] = 0x240;
            gModelCoords[0].coord.t[2] = 0x1800;
            gDmSteps[2]++;
        case 1:
            if (gPad2Held & 0x20) {
                gModelRots[0].vy += 0x10;
            }
            if (gPad2Held & 0x80) {
                gModelRots[0].vy -= 0x10;
            }
            if (gPad2Held & 0x40) {
                gModelRots[0].vx += 8;
            }
            if (gPad2Held & 0x10) {
                gModelRots[0].vx -= 8;
            }
            if (gPad2Held & 0x8) {
                gModelRots[0].vz += 8;
            }
            if (gPad2Held & 0x2) {
                gModelRots[0].vz -= 8;
            }
            if (gPad2Held & 0x2000) {
                gModelCoords[0].coord.t[0] += 0x10;
            }
            if (gPad2Held & 0x8000) {
                gModelCoords[0].coord.t[0] -= 0x10;
            }
            if (gPad2Held & 0x4000) {
                gModelCoords[0].coord.t[1] += 0x10;
            }
            if (gPad2Held & 0x1000) {
                gModelCoords[0].coord.t[1] -= 0x10;
            }
            if (gPad2Held & 0x4) {
                gModelCoords[0].coord.t[2] += 0x40;
            }
            if (gPad2Held & 0x1) {
                gModelCoords[0].coord.t[2] -= 0x40;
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
                Text_DrawGlyph(gDebugSpeciesNames[gDmVars[0]][i], i * 12 + 0xA0, 0x10, 3);
            }
            if (gDebugForms[gDmVars[1]].unk0 == 0) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x40, 0x40, 0, 0, 0x1000, 0x1000, 0);
            }
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(gDebugFormNames[gDmVars[1]][i], i * 12 + 0xA0, 0x20, 3);
            }
            Model_Draw(0, 0);
            if (gPadPressed & 0x20) {
                gDmSteps[2] = 0;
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
        if (gFade.unk6 == 0) {
            gDmSteps[1]++;
        }
        break;
    default:
        gAttractSkip.returnToTitleMenu = 1;
        gMode.w = 0x10002;
        gDmModeState.w = 0;
        break;
    }
    if (gPadPressed & 8) {
        Snd_PlayXa(gDebugXaTracks[gDebugXaIndex]);
        if (++gDebugXaIndex >= 0x2D) {
            gDebugXaIndex = 0;
        }
    }
    if (gPadPressed & 4) {
        Snd_PlayXa(gDebugXaTracks[gDebugXaIndex]);
        if (--gDebugXaIndex < 0) {
            gDebugXaIndex = 0x2C;
        }
    }
    if (gPadPressed & 2) {
        Snd_PlayXa(gDebugXaTracks[gDebugXaIndex]);
    }
    FntPrint(gDebugXaIndexFormat, gDebugXaIndex);
    Snd_UpdateXa();
    FntPrint(gDebugXaStartFormat, D_800922E0);
    FntPrint(gDebugXaPositionFormat, gXaPosition);
    FntPrint(gDebugXaEndFormat, D_80091DF0);
    FntPrint(gDebugXaDoneFormat, gXaDone);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}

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
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortSprite(GsSPRITE *, GsOT *, s32);

/* US 0x800A06CC (JOB/DM.X) */
void Debug_ViewDragons(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;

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
        gDmSteps[1]++;
    case 3:
        switch (gDmSteps[2]) {
        case 0:
            gDmVars[0] = gDmVars[1];
            Gfx_InitView();
            Model_LoadDragon(0, gRosterForms[gDmVars[0]].species, gModelForms[gRosterForms[gDmVars[0]].path][gRosterForms[gDmVars[0]].stage]);
            Model_LoadGearFiles();
            Model_UnpackGear(0, gRosterForms[gDmVars[0]].weapon, gRosterForms[gDmVars[0]].reflector);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gModelRots[0].vx = -0x20;
            gModelRots[0].vy = 0x850;
            gModelRots[0].vz = 0x800;
            gModelCoords[0].coord.t[0] = -0xA0;
            gModelCoords[0].coord.t[1] = 0x200;
            gModelCoords[0].coord.t[2] = 0x1400;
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
            x = 0xA0;
            y = 0x20;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    Text_DrawGlyph(gDebugBodyLabels[i][j], x + j * 16, y + i * 16, 3);
                }
                Text_DrawGlyph(gDebugBodyUnits[i], x + 0x78, y + i * 16, 3);
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(gDebugStatLabels[i][j], x + j * 16, y + 0x40 + i * 16, 3);
                }
                Text_DrawGlyph(gDebugStatUnits[i], x + 0x78, y + 0x40 + i * 16, 3);
            }
            Text_DrawGlyph(8, x + 0x68, y + 0x10, 3);
            for (k = 0; k < 6; k++) {
                Text_DrawGlyph(gRosterNames[gDmVars[0]][k], x + 0x28 + k * 16, y, 3);
            }
            Text_DrawNumber(gRosterStats[gDmVars[0]].weight, x + 0x60, y + 0x20, 3);
            Text_DrawNumber(gRosterStats[gDmVars[0]].hp, x + 0x60, y + 0x30, 3);
            Text_DrawGlyph(*gTypeNames[gRosterForms[gDmVars[0]].type], x + 0x68, y + 0x40, 3);
            Text_DrawGlyph(0x4AB, x + 0x78, y + 0x40, 3);
            Text_DrawNumber(gRosterStats[gDmVars[0]].special, x + 0x60, y + 0x50, 3);
            Text_DrawNumber(gRosterStats[gDmVars[0]].attacks, x + 0x68, y + 0x60, 2);
            Text_DrawNumber(gRosterStats[gDmVars[0]].muscle, x + 0x60, y + 0x70, 3);
            Text_DrawNumber(gRosterStats[gDmVars[0]].speed, x + 0x60, y + 0x80, 3);
            if (gPadRepeat & 0x8) {
                if (++gDmVars[1] >= 0x1D0) {
                    gDmVars[1] = 0;
                }
            }
            if (gPadRepeat & 0x4) {
                if (--gDmVars[1] < 0) {
                    gDmVars[1] = 0x1CF;
                }
            }
            for (k = 0; k < 6; k++) {
                Text_DrawGlyph(gRosterNames[gDmVars[1]][k], x + 0x28 + k * 16, 0xD0, 3);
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
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}

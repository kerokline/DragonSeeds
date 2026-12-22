#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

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
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
} Song;

typedef struct {
    s16 unk0[7];
} Info;

typedef struct {
    s32 unk0[5];
} S20;

extern Mode gDmModeState;
extern s32 gDmVars[];
extern s32 gDmSteps[];
extern s32 gDmStep;
extern s32 gDmSubStep;
extern Song D_800AD864[];
extern u8 D_800B008C[][6];
extern s16 D_800B00D4[][2];
extern s16 D_800B00E4[];
extern s16 D_800B00EC[][4];
extern s16 D_800B011C[];
/* JP (JP disc) has names of 6 glyphs, not 10, and the entries of
   D_800A954C are 4 bytes, not 14. */
#ifdef VERSION_JP
typedef struct {
    s16 unk0[2];
} Info2;
extern s16 D_800AB424[][6];
extern Info2 D_800A954C[];
#else
typedef Info Info2;
extern s16 D_800AB424[][10];
extern Info2 D_800A954C[];
#endif
extern Info D_800AE344[];
extern s16 gModelRots[];
extern Voice gModelCoords;
extern s32 gPad2Held;
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s16 D_8008A756;
extern s32 gReturnToTitleMenu;
extern s32 gMode;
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
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x800A06CC (JOB/DM.X) */
void Debug_ViewDragons(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;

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
        gDmSteps[1]++;
    case 3:
        switch (gDmSteps[2]) {
        case 0:
            gDmVars[0] = gDmVars[1];
            Gfx_InitView();
            Model_LoadDragon(0, D_800AD864[gDmVars[0]].b0, D_800B008C[D_800AD864[gDmVars[0]].b3][D_800AD864[gDmVars[0]].b2]);
            Model_LoadGearFiles();
            Model_UnpackGear(0, D_800AD864[gDmVars[0]].b4, D_800AD864[gDmVars[0]].b5);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gModelRots[0] = -0x20;
            gModelRots[1] = 0x850;
            gModelRots[2] = 0x800;
            gModelCoords.unk18 = -0xA0;
            gModelCoords.unk1C = 0x200;
            gModelCoords.unk20 = 0x1400;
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
            x = 0xA0;
            y = 0x20;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    Text_DrawGlyph(D_800B00D4[i][j], x + j * 16, y + i * 16, 3);
                }
                Text_DrawGlyph(D_800B00E4[i], x + 0x78, y + i * 16, 3);
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(D_800B00EC[i][j], x + j * 16, y + 0x40 + i * 16, 3);
                }
                Text_DrawGlyph(D_800B011C[i], x + 0x78, y + 0x40 + i * 16, 3);
            }
            Text_DrawGlyph(8, x + 0x68, y + 0x10, 3);
            for (k = 0; k < 6; k++) {
                Text_DrawGlyph(D_800AB424[gDmVars[0]][k], x + 0x28 + k * 16, y, 3);
            }
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[0], x + 0x60, y + 0x20, 3);
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[2], x + 0x60, y + 0x30, 3);
            Text_DrawGlyph((&D_800A954C[D_800AD864[gDmVars[0]].b1])->unk0[0], x + 0x68, y + 0x40, 3);
            Text_DrawGlyph(0x4AB, x + 0x78, y + 0x40, 3);
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[3], x + 0x60, y + 0x50, 3);
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[4], x + 0x68, y + 0x60, 2);
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[5], x + 0x60, y + 0x70, 3);
            Text_DrawNumber(D_800AE344[gDmVars[0]].unk0[6], x + 0x60, y + 0x80, 3);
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
                Text_DrawGlyph(D_800AB424[gDmVars[1]][k], x + 0x28 + k * 16, 0xD0, 3);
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
    func_80035610(&D_800922B4, &gOt3[D_800972FC], 1);
}

/* NewGame_RunScenes, JOB/DM.X US 0x800A35B4: the first scenes of a new game. */
#include "common.h"

/* JP (JP disc): the save is smaller (0xD80 bytes, the fields after the name are
   0x10 or 0x20 lower), names have 8 glyphs, the pad masks are other, and there
   is no pause flag. */
#ifdef VERSION_JP
#define SAVE_SIZE 0xD80
#define SAVE_CUT 0x20
#define NAME_LEN 8
#define TEXT_SIZE 0x11
#define TAG_SIZE 4
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define BLANK_TEXT D_8009DCAC /* JP has one copy of this text, US has two */
#define NOT_PAUSED 1
#define SLIDE_DONE 1
#define FADE_LOW(c) ((c) < 0x80)
#else
#define SAVE_SIZE 0x1000
#define SAVE_CUT 0
#define NAME_LEN 10
#define TEXT_SIZE 0x17
#define TAG_SIZE 8
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define BLANK_TEXT D_8009D9BC
#define NOT_PAUSED (gPadPaused == 0)
#define SLIDE_DONE (gDmVars[6] == 0)
#define FADE_LOW(c) ((s8)(c) >= 0)
#endif

typedef struct {
    u8 pad0[0x4];
    s16 x;
    s16 y;
    u8 pad8[0x14 - 0x8];
    u8 r;
    u8 g;
    u8 b;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u8 pad0[0xC];
    u8 r;
    u8 g;
    u8 b;
    u8 padF;
} Rect;

typedef struct {
    s32 unk0[5];
} S20;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[3];
} D_8005AC58_t;

typedef struct {
    u8 pad0[0x3];
    u8 len;
    u32 code;
} Tpage;

typedef struct {
    s32 x;
    s32 y;
    s32 h;
    s32 v;
} Band;

typedef struct {
    char s[TEXT_SIZE];
} Str17;

typedef struct {
    u8 s[TAG_SIZE];
} Str8;

typedef struct {
    u8 pad0[0x200];
    s16 name[NAME_LEN];
    u8 pad214[0x322 - 0x214 - SAVE_CUT / 2 + (10 - NAME_LEN) * 2];
    u8 unk322;
    u8 pad323[0x35A - 0x323 - SAVE_CUT / 2];
    s16 unk35A;
    u8 pad35C[0x366 - 0x35C];
    s16 unk366;
    u8 pad368[0x380 - 0x368];
    u8 unk380;
    u8 pad381;
    s16 unk382;
    s16 unk384;
    u8 pad386[0x38F - 0x386];
    u8 unk38F;
    u8 unk390;
    u8 pad391;
    u8 unk392;
    u8 unk393;
    u8 unk394;
    u8 unk395;
    u8 unk396;
    u8 pad397;
    u8 unk398;
    u8 unk399;
    u8 unk39A;
    u8 pad39B;
    s16 unk39C;
    s16 unk39E;
    u8 pad3A0[SAVE_SIZE - 0x3A0 + SAVE_CUT];
} Fighter;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

extern s16 D_8008A962;
extern s16 D_8008A756;
extern s16 D_800972FC;
extern s32 gDmSteps[];
extern s32 D_800C254C;
extern s32 gDlgCurCode;
extern s32 gPlayerNameSums[];
extern char gPlayerNameString[];
extern s16 gPlayerNameCodes[];
extern s32 D_800C26D8[];
extern s32 gDmVars[];
extern s32 D_800863A0;
extern Str8 gOptionSets;
extern Str8 gOptions;
extern s8 gNowLoading;
extern Str17 D_8008A858;
extern Str17 BLANK_TEXT;
extern char D_8009DBE8[];
extern char D_8009DBEC[];
extern Fighter gSave[];
extern D_80084340_t gBattleSetup;
extern s32 gBattleCtx[];
extern s32 gStoryState;
#ifndef VERSION_JP
extern s32 gPadPaused;
#endif
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Sprite gSprites[];
extern Sprite D_80092078[];
extern Sprite D_80092290[];
extern Rect gBoxes[];
extern S20 gOt2[];
extern S20 gOt3[];
extern D_8005AC58_t gOt0[];
extern Tpage D_80092158[];
extern s16 gModelRots[];
extern s32 gModelCoords[];
extern s32 D_80092150;
extern Band D_800B12D8[];
extern u16 D_800B0B1C[];
extern u16 D_800B0B7C[];
extern u16 D_800B0CD8[];
extern u16 D_800B0E20[];
extern u16 *D_800B12B0[];
extern u16 *D_800B12C4[];
extern s16 D_800B1308[];

void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void NewGame_LoadPictures(void);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Dlg_InitWindow(s32, s32, s32, s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Mem_Clear(void *, s32);
void Snd_PlayBgm(s32);
void Tim_LoadBackground(s32);
void Lzss_Decode(s32, s32, s32);
void Tim_LoadAt(s32, s32, s32, s32, s32);
void func_80046C6C(s32);
void Fade_Start(s32, s32, s32, s32);
void func_80035610(Sprite *, S20 *, s32);
void func_80035360(Rect *, S20 *, s32);
void func_80035440(Sprite *, D_8005AC58_t *, s32);
s32 func_800340D0(s32);
void Dlg_Reset(void);
void Dlg_DrawPages(u16 *, s32, s32);
void Dlg_DrawPageIcon(s32);
void Dlg_AnimateFace(s32);
void Portrait_Draw(s32, s32, s32, s32);
void NameEntry_Reset(void);
s32 NameEntry_Run(s32, s32, s32, s32, s32);
void Portrait_Load(s32);
void Snd_FadeBgm(s32, s32, s32, s32);
void Snd_StopBgm(s32);
void func_80049ED0(void *, void *);
void func_8004A140(char *, ...);
void Gfx_InitView(void);
void Model_LoadDragon(s32, s32, s32);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32, s32, s32);
void Model_InitCoords(void);
void Model_LinkObjects(s32, s32, s32);
void Model_SetAnim(s32, s32);
void Model_Draw(s32, s32);
void func_80049960(s32, Tpage *);
void Menu_ResetChoiceBox(s32);
void Menu_DrawChoiceBox(s32, s32, s32);
void Snd_PlaySe(s32);

static __inline__ void DrawBand(Band *tbl, s32 k) {
    Band *b = &tbl[k];

    Sprite_Set(8, 1, b->x, b->y, 0x1000000, 0, b->v + gDmVars[5], 0x100, b->h, 0, (u8)b->y,
                  0x2C0, 0x1F0);
    Sprite_Set(9, 1, b->x + 0x80, b->y, 0x1000000, 0x100, b->v + gDmVars[5], 0x40, b->h, 0,
                  (u8)b->y, 0x2C0, 0x1F0);
}

/* US 0x800A35B4 (JOB/DM.X) */
void NewGame_RunScenes(void) {
    s32 i;
    s32 base;
    s32 n;
    s32 x;

    if (D_8008A962 != 0) {
        Snd_Unload(4);
        Snd_LoadBgm(0);
        NewGame_LoadPictures();
        for (i = 14; i >= 0; i--) {
            gDmVars[i] = 0;
        }
        gDmSteps[0] = 0;
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Box_Set(1, 0x60000000, -4, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
        Box_Set(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(6, 1, 0x240, 0x100, 0x1000000, 0, 0, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(2, 1, 0x280, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F1);
        Sprite_Set(3, 1, 0x300, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F1);
        Mem_Clear(&gSave[0], SAVE_SIZE);
        Mem_Clear(&gSave[1], SAVE_SIZE);
        Snd_PlayBgm(0);
        D_800863A0 = 1;
        D_8008A962 = 0;
    }
    switch (gDmSteps[0]) {
    case 0:
        Tim_LoadBackground(0xC);
        base = 0x80160000;
        i = ((s32 *)(base + 4))[11];
        i += base;
        Lzss_Decode(i, 0x80120000, 0);
        Tim_LoadAt(0x80120000, 0x1C0, 0x100, 0x2C0, 0x1F0);
        func_80046C6C(0);
        i = ((s32 *)(base + 4))[10];
        i += base;
        Lzss_Decode(i, 0x80120000, 0);
        Tim_LoadAt(0x80120000, 0x1C0, 0xF0, 0x2C0, 0x1F0);
        func_80046C6C(0);
        i = ((s32 *)(base + 4))[13];
        i += base;
        Lzss_Decode(i, 0x80120000, 0);
        Tim_LoadAt(0x80120000, 0x280, 0, 0x2C0, 0x1F1);
        func_80046C6C(0);
        gDmVars[4] = 0;
        gDmVars[5] = 0;
        gDmVars[6] = 0;
        gSprites[2].r = gSprites[2].g = gSprites[2].b = 0;
        gSprites[3].r = gSprites[3].g = gSprites[3].b = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[0]++;
    case 1:
        func_80035610(&gSprites[2], &gOt3[D_800972FC], 0);
        func_80035610(&gSprites[3], &gOt3[D_800972FC], 0);
        for (i = 0; i < 2; i++) {
            DrawBand(D_800B12D8, i);
            func_80035610(&gSprites[8], &gOt3[D_800972FC], 1);
            func_80035610(&gSprites[9], &gOt3[D_800972FC], 1);
        }
        DrawBand(D_800B12D8, 2);
        if (++gDmVars[4] >= 60) {
            gDmSteps[0]++;
        }
        break;
    case 2:
        Dlg_Reset();
        gDmSteps[0]++;
    case 3:
        if (gDmVars[6] < 0x3F9) {
            if (NOT_PAUSED) {
                gDmVars[6] += 8;
            }
        } else {
            gDmSteps[0]++;
        }
        if (FADE_LOW(gSprites[2].r) && NOT_PAUSED) {
            gSprites[2].r = gSprites[2].g = gSprites[2].b += 2;
            gSprites[3].r = gSprites[3].g = gSprites[3].b += 2;
        }
        gSprites[2].y = gSprites[3].y = ((func_800340D0(gDmVars[6]) * 104) >> 12) - 0x78;
        gDmVars[5] = -((func_800340D0(gDmVars[6]) * 272) >> 12);
        func_80035610(&gSprites[2], &gOt3[D_800972FC], 0);
        func_80035610(&gSprites[3], &gOt3[D_800972FC], 0);
        for (i = 0; i < 2; i++) {
            DrawBand(D_800B12D8, i);
            func_80035610(&gSprites[8], &gOt3[D_800972FC], 1);
            func_80035610(&gSprites[9], &gOt3[D_800972FC], 1);
        }
        DrawBand(D_800B12D8, 2);
        break;
    case 4:
        gDmVars[4] = 0;
        gSprites[9].y = gSprites[8].y = -0x78;
        gDmSteps[0]++;
    case 5:
        func_80035610(&gSprites[2], &gOt3[D_800972FC], 0);
        func_80035610(&gSprites[3], &gOt3[D_800972FC], 0);
        if (NOT_PAUSED) {
            gDmVars[4]++;
        }
        if (gDmVars[4] >= 0x30) {
            gDmSteps[0]++;
        }
        break;
    case 6:
        Dlg_Reset();
        gDmSteps[0]++;
    case 7:
        Dlg_DrawPages(D_800B0B1C, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        func_80035610(&gSprites[2], &gOt3[D_800972FC], 0);
        func_80035610(&gSprites[3], &gOt3[D_800972FC], 0);
        if (gDlgCurCode == -1) {
            gDmSteps[0]++;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 9:
        func_80035610(&gSprites[2], &gOt3[D_800972FC], 0);
        func_80035610(&gSprites[3], &gOt3[D_800972FC], 0);
        if (D_8008A756 == 0) {
            gDmSteps[0]++;
        }
        break;
    case 10:
        Portrait_Load(0);
        Tim_LoadBackground(8);
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 11:
        if (D_8008A756 == 0) {
            gDmSteps[0]++;
        }
        break;
    case 12:
        gDmVars[4] = 0;
        gDmSteps[0]++;
    case 13:
        if (++gDmVars[4] >= 30) {
            gDmSteps[0]++;
        }
        break;
    case 14:
        gDmVars[4] = 0;
        gDmVars[6] = 0xB0;
        gSprites[5].x = -0xA0;
        gSprites[6].x = 0x60;
        gDmSteps[0]++;
    case 15:
        if (gDmVars[6] > 0) {
            if (NOT_PAUSED) {
                gDmVars[6] -= 0x10;
            }
        } else {
            gDmVars[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(gDmVars[6] - 8, -0x68, gDmVars[2], 0x30);
        if (NOT_PAUSED) {
            gDmVars[4]++;
        }
        if (gDmVars[4] >= 30 && SLIDE_DONE) {
            gDmSteps[0]++;
        }
        break;
    case 16:
        Dlg_Reset();
        gDmSteps[0]++;
    case 17:
        Dlg_DrawPages(D_800B0B7C, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x30);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgCurCode == -1) {
            gDmSteps[0]++;
        }
        break;
    case 18:
        NameEntry_Reset();
        Sprite_Set(5, 1, 0x2C0, 0, 0x1000000, 0x10, 0x18, 0x80, 0xB8, 0, 0, 0x2C0, 0x1F1);
        base = 0x80160000;
        i = ((s32 *)(base + 4))[14];
        i += base;
        Lzss_Decode(i, 0x80120000, 0);
        Tim_LoadAt(0x80120000, 0x2C0, 0, 0x2C0, 0x1F1);
        func_80046C6C(0);
        gDmVars[4] = 0;
        gDmVars[6] = 0;
        gDmVars[7] = 0;
        Box_Set(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        gBoxes[2].r = gBoxes[2].g = gBoxes[2].b = 0;
        gDmSteps[0]++;
    case 19:
        if (gDmVars[6] < 0xB0) {
            if (NOT_PAUSED) {
                gDmVars[6] += 0x10;
            }
        } else {
            gDmVars[6] = 0xB0;
        }
        if (gBoxes[2].r < 0x40) {
            gBoxes[2].r += 4;
            gBoxes[2].g += 4;
            gBoxes[2].b += 4;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(gDmVars[6] - 8, -0x68, gDmVars[2], 0x30);
        i = (func_800340D0(gDmVars[7]) * 198) >> 12;
        x = (func_800340D0(gDmVars[7]) * 312) >> 12;
        NameEntry_Run(0, x - 0xA0, 0x18, i - 0xA0, 0xA8);
        func_80035360(&gBoxes[2], &gOt3[D_800972FC], 0);
        gSprites[5].x = i - 0x156;
        func_80035610(&gSprites[5], &gOt2[D_800972FC], 0);
        if (gDmVars[7] >= 0x400) {
            gDmVars[7] = 0x400;
        } else if (NOT_PAUSED) {
            gDmVars[7] = (gDmVars[7] + 0x40) & 0xFFF;
        }
        if (NOT_PAUSED) {
            gDmVars[4]++;
        }
        if (gDmVars[4] >= 30) {
            gDmSteps[0]++;
        }
        break;
    case 20:
        NameEntry_Reset();
        gDmSteps[0]++;
    case 21:
        if (NameEntry_Run(1, 0x98, 0x18, 0x26, 0xA8) != 0) {
            gDmSteps[0]++;
            for (i = NAME_LEN - 1; i >= 0; i--) {
                gSave[0].name[i] = 0;
            }
            for (i = 0; i < NAME_LEN; i++) {
                gSave[0].name[i] = gPlayerNameCodes[i];
            }
            D_8008A858 = BLANK_TEXT;
            func_80049ED0(&D_8008A858, gPlayerNameString);
            func_8004A140(D_8009DBE8, &D_8008A858);
            {
                s32 *q = &D_800863A0 - 0x10; /* US 0x80086360 */

                q[0x11] = gPlayerNameSums[0];
                q[0x12] = gPlayerNameSums[1];
            }
        }
        func_80035610(&gSprites[5], &gOt2[D_800972FC], 0);
        func_80035360(&gBoxes[2], &gOt3[D_800972FC], 0);
        break;
    case 22:
        gDmVars[4] = 0;
        gDmVars[6] = 0xB0;
        gDmVars[7] = 0x400;
        gDmSteps[0]++;
    case 23:
        if (gDmVars[6] > 0) {
            if (NOT_PAUSED) {
                gDmVars[6] -= 0x10;
            }
        } else {
            gDmVars[6] = 0;
        }
        if (gBoxes[2].r != 0) {
            gBoxes[2].r -= 4;
            gBoxes[2].g -= 4;
            gBoxes[2].b -= 4;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(gDmVars[6] - 8, -0x68, gDmVars[2], 0x30);
        i = (func_800340D0(gDmVars[7]) * 214) >> 12;
        x = (func_800340D0(gDmVars[7]) * 328) >> 12;
        NameEntry_Run(0, x - 0xB0, 0x18, i - 0xB0, 0xA8);
        func_80035360(&gBoxes[2], &gOt3[D_800972FC], 0);
        gSprites[5].x = i - 0x166;
        func_80035610(&gSprites[5], &gOt2[D_800972FC], 0);
        if (gDmVars[7] >= 0x800) {
            gDmVars[7] = 0x800;
        } else if (NOT_PAUSED) {
            gDmVars[7] = (gDmVars[7] + 0x40) & 0xFFF;
        }
        if (NOT_PAUSED) {
            gDmVars[4]++;
        }
        if (gDmVars[4] >= 30) {
            gDmSteps[0]++;
        }
        break;
    case 24:
        Dlg_Reset();
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        gDmSteps[0]++;
    case 25:
        Dlg_DrawPages(D_800B0CD8, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x30);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgCurCode == -1) {
            gDmSteps[0]++;
        }
        break;
    case 26:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gDmSteps[0]++;
    case 27:
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x30);
        if (D_8008A756 == 0) {
            Snd_StopBgm(0);
            gDmSteps[0]++;
        }
        break;
    case 28:
        Portrait_Load(4);
        Tim_LoadBackground(9);
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Snd_Unload(4);
        Snd_LoadBgm(1);
        Snd_PlayBgm(0);
        Gfx_InitView();
        Model_LoadDragon(0, 0, 1);
        Model_LoadGearFiles();
        Model_UnpackGear(0, 2, 2);
        Model_InitCoords();
        Model_LinkObjects(0, 0, 0);
        Model_SetAnim(0, 0);
        gModelRots[0] = -0x20;
        gModelRots[1] = 0x960;
        gModelRots[2] = 0x800;
        gModelCoords[6] = -0x80;
        gModelCoords[7] = 0x1A0;
        gModelCoords[8] = 0x600;
        gDmSteps[0]++;
    case 29:
        Model_Draw(0, 0);
        if (D_8008A756 == 0) {
            gDmSteps[0]++;
        }
        break;
    case 30:
        gDmVars[4] = 0;
        gDmSteps[0]++;
    case 31:
        Model_Draw(0, 0);
        if (++gDmVars[4] >= 30) {
            gDmSteps[0]++;
        }
        break;
    case 32:
        Dlg_Reset();
        D_80092158[0].len = 1;
        D_80092158[0].code = 0xE1000000;
        D_80092158[1].len = 1;
        D_80092158[1].code = 0xE1000000;
        gDmSteps[0]++;
    case 33:
        Model_Draw(0, 0);
        Dlg_DrawPages(D_800B0E20, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        func_80049960(gOt0[D_800972FC].unk4 + 0x10, &D_80092158[D_800972FC]);
        if (gDlgCurCode == -1) {
            gDmSteps[0]++;
        }
        break;
    case 34:
        gDmVars[4] = 0;
        gDmVars[6] = 0xB0;
        gSprites[5].x = -0xA0;
        gSprites[6].x = 0x60;
        gDmSteps[0]++;
    case 35:
        Model_Draw(0, 0);
        if (gDmVars[6] > 0) {
            if (NOT_PAUSED) {
                gDmVars[6] -= 0x10;
            }
        } else {
            gDmVars[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(gDmVars[6] - 8, -0x68, gDmVars[2], 0x38);
        if (NOT_PAUSED) {
            gDmVars[4]++;
        }
        if (gDmVars[4] >= 30) {
            gDmSteps[0]++;
        }
        break;
    case 36:
        Dlg_Reset();
        D_800C26D8[0] = 0;
        D_800C26D8[1] = 0;
        gDmSteps[0]++;
    case 37:
        Model_Draw(0, 0);
        switch (D_800C26D8[0]) {
        case 0:
            Dlg_Reset();
            Menu_ResetChoiceBox(0);
            D_800C254C = 0;
            D_800C26D8[0]++;
        case 1:
            Dlg_DrawPages(D_800B12C4[D_800C26D8[1]], 8, 0xB0);
            Dlg_DrawPageIcon(4);
            if (gDlgCurCode == -1) {
                if (D_80092150 != 0) {
                    if (D_800C26D8[1] < 4 && (gPadRepeat & 0x5000)) {
                        Snd_PlaySe(0);
                        D_800C254C++;
                    }
                    D_800C254C &= 1;
                    if (gPadPressed & PAD_OK) {
                        if (D_800C254C == 0) {
                            Snd_PlaySe(1);
                            D_800C26D8[0] = 2;
                        } else {
                            Snd_PlaySe(1);
                            D_800C26D8[0] = 0;
                            D_800C26D8[1]++;
                        }
                        break;
                    } else if (gPadPressed & PAD_BACK) {
                        if (D_800C26D8[1] < 4) {
                            Snd_PlaySe(4);
                            D_800C26D8[0] = 0;
                            D_800C26D8[1]++;
                            break;
                        }
                    }
                }
                n = 1;
                if (D_800C26D8[1] < 4) {
                    n = 2;
                }
                Menu_DrawChoiceBox(D_800C254C, D_800B1308[D_800C26D8[1]], n);
            }
            break;
        case 2:
            Dlg_Reset();
            D_800C26D8[0]++;
        case 3:
            Dlg_DrawPages(D_800B12B0[D_800C26D8[1]], 8, 0xB0);
            Dlg_DrawPageIcon(4);
            if (gDlgCurCode == -1) {
                gDmSteps[0]++;
            }
            break;
        default:
            gDmSteps[0]++;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x38);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        func_80049960(gOt0[D_800972FC].unk4 + 0x10, &D_80092158[D_800972FC]);
        break;
    case 38:
        gOptions = gOptionSets;
        gSave[0].unk35A = 0xA0;
        gSave[0].unk366 = 0xB8;
        gSave[0].unk380 = 4;
        gSave[0].unk39C = 0;
        gSave[0].unk39E = 1;
        gSave[0].unk322 = 1;
        gSave[0].unk384 = 0x14;
        gSave[0].unk382 = 0x28;
        gSave[0].unk38F = 2;
        gSave[0].unk390 = 0xA;
        gSave[0].unk392 = 6;
        gSave[0].unk393 = 0;
        gSave[0].unk394 = 3;
        gSave[0].unk395 = 2;
        gSave[0].unk396 = 0x50;
        gSave[0].unk398 = 2;
        gSave[0].unk399 = 0;
        gSave[0].unk39A = 3;
        gSave[1].unk35A = 0x1A4;
        gSave[1].unk366 = 0x1B8;
        gSave[1].unk380 = 0x63;
        gSave[1].unk39C = 0;
        gSave[1].unk39E = 5;
        gSave[1].unk322 = 0;
        gSave[1].unk384 = 0x22;
        gSave[1].unk382 = 0x19;
        gSave[1].unk38F = 0x38;
        gSave[1].unk390 = 0xA;
        gSave[1].unk392 = 4;
        gSave[1].unk393 = 2;
        gSave[1].unk394 = 3;
        gSave[1].unk395 = 0x24;
        gSave[1].unk396 = 0x50;
        gSave[1].unk398 = 4;
        gSave[1].unk399 = 2;
        gSave[1].unk39A = 3;
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gDmSteps[0]++;
    case 39:
        Model_Draw(0, 0);
        Dlg_DrawPages(D_800B12B0[D_800C26D8[1]], 8, 0xB0);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x38);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        func_80049960(gOt0[D_800972FC].unk4 + 0x10, &D_80092158[D_800972FC]);
        if (D_8008A756 == 0) {
            Snd_StopBgm(0);
            gDmSteps[0]++;
        }
        break;
    case 40:
        gNowLoading = 1;
        gBattleSetup.unk0 = 1;
        gBattleSetup.unk2 = 0;
        gBattleSetup.unk4 = 0;
        gBattleSetup.unk6 = 1;
        gBattleSetup.unk8 = 0;
        gBattleSetup.unkA = 0;
        gBattleCtx[0] = 0;
        gBattleCtx[1] = 0;
        gBattleCtx[5] = 0;
        gBattleCtx[2] = 4;
        gBattleCtx[3] = 4;
        gBattleCtx[6] = 0;
        gBattleCtx[8] = 0;
        gBattleCtx[7] = 0;
        gBattleCtx[9] = 0;
        gBattleCtx[10] = 0;
        gBattleCtx[11] = 0;
        gBattleCtx[12] = 0;
        ++gDmSteps[0];
    default:
        func_8004A140(D_8009DBEC);
        gStoryState = 0x10002;
        break;
    }
    if (gDmSteps[0] < 0x28) {
        for (i = 0; i < 2; i++) {
            func_80035610(&D_80092290[i], &gOt3[D_800972FC], 1);
        }
    }
}

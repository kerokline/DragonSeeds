/* NewGame_RunScenes, JOB/DM.X US 0x800A35B4: the first scenes of a new game. */
#include "dm.h"
#include "smooth.h"

/* JP (JP disc): the save is smaller (0xD80 bytes, the fields after the name are
   0x10 or 0x20 lower), names have 8 glyphs, the pad masks are other, and there
   is no pause flag. */
#ifdef VERSION_JP
#define SAVE_SIZE 0xD80
#define SAVE_CUT 0x20
#define NAME_LEN 8
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define BLANK_TEXT gBlankNameString /* JP has one copy of this text, US has two */
#define NOT_PAUSED 1
#define SLIDE_DONE 1
#define FADE_LOW(c) ((c) < 0x80)
#else
#define SAVE_SIZE 0x1000
#define SAVE_CUT 0
#define NAME_LEN 10
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define BLANK_TEXT gBlankSaveTitle
#define NOT_PAUSED (gPadPaused == 0)
#define SLIDE_DONE (gDmVars[6] == 0)
#define FADE_LOW(c) ((s8)(c) >= 0)
#endif

void Snd_Unload(s32);
void Snd_LoadBgm(s32);
void NewGame_LoadPictures(void);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Dlg_InitWindow(s32, s32, s32, s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Mem_Clear(void *, s32);
void Snd_PlayBgm(s32);
void Tim_LoadBackground(s32);
void Lzss_Decode(void *, void *, u8 *);
void Tim_LoadAt(void *, s32, s32, s32, s32);
void DrawSync(s32);
void Fade_Start(s32, s32, s32, s32);
void GsSortSprite(GsSPRITE *, GsOT *, s32);
void GsSortBoxFill(GsBOXF *, GsOT *, s32);
void GsSortPoly(GsSPRITE *, GsOT *, s32);
s32 rsin(s32);
void Dlg_Reset(void);
void Dlg_DrawPages(u16 *, s32, s32);
void Dlg_DrawPageIcon(s32);
void Dlg_AnimateFace(s32);
void Portrait_Draw(s32, s32, s32, s32);
void NameEntry_Reset(void);
s32 NameEntry_Run(s32, s32, s32, s32, s32);
void Portrait_Load(s32);
void Snd_FadeBgm(s32, s32, s32, s32);
void Snd_PauseBgm(s32);
void strcpy(void *, void *);
void *memcpy(void *dst, const void *src, u32 n);
void printf(char *, ...);
void Gfx_InitView(void);
void Model_LoadDragon(s32, s32, s32);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32, s32, s32);
void Model_InitCoords(void);
void Model_LinkObjects(s32, s32, s32);
void Model_SetAnim(s32, s32);
void Model_Draw(s32, s32);
void AddPrim(void *, TpagePrim *);
void Menu_ResetChoiceBox(s32);
void Menu_DrawChoiceBox(s32, s32, s32);
void Snd_PlaySe(s32);

static __inline__ void DrawBand(SceneBand *tbl, s32 k) {
    SceneBand *b = &tbl[k];

    Sprite_Set(8, 1, b->x, b->y, 0x1000000, 0, b->v + gDmVars[5], 0x100, b->h, 0, (u8)b->y,
                  0x2C0, 0x1F0);
    Sprite_Set(9, 1, b->x + 0x80, b->y, 0x1000000, 0x100, b->v + gDmVars[5], 0x40, b->h, 0,
                  (u8)b->y, 0x2C0, 0x1F0);
}

/* US 0x800A35B4 (JOB/DM.X) */
void NewGame_RunScenes(void) {
    s32 i;
    u8 *base;
    s32 n;
    s32 x;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gStoryState.s.unk2 != 0) {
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
        gSession[0].unk40 = 1;
        gStoryState.s.unk2 = 0;
    }
    switch (gDmSteps[0]) {
    case 0:
        Tim_LoadBackground(0xC);
        base = PS1_ADDR(0x80160000);
        i = ((s32 *)(base + 4))[11];
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x1C0, 0x100, 0x2C0, 0x1F0);
        DrawSync(0);
        i = ((s32 *)(base + 4))[10];
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x1C0, 0xF0, 0x2C0, 0x1F0);
        DrawSync(0);
        i = ((s32 *)(base + 4))[13];
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, 0, 0x2C0, 0x1F1);
        DrawSync(0);
        gDmVars[4] = 0;
        gDmVars[5] = 0;
        gDmVars[6] = 0;
        gSprites[2].r = gSprites[2].g = gSprites[2].b = 0;
        gSprites[3].r = gSprites[3].g = gSprites[3].b = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[0]++;
    case 1:
        SMOOTH_SLIDE(13, 0, gSprites[2].y);
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
        GsSortSprite(&gSprites[3], &gOt3[gActiveBuffer], 0);
        SMOOTH_SLIDE(14, 0, gDmVars[5]);
        for (i = 0; i < 2; i++) {
            DrawBand(gNewGameBands, i);
            GsSortSprite(&gSprites[8], &gOt3[gActiveBuffer], 1);
            GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
        }
        SMOOTH_SLIDE_END();
        DrawBand(gNewGameBands, 2);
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
        gSprites[2].y = gSprites[3].y = ((rsin(gDmVars[6]) * 104) >> 12) - 0x78;
        gDmVars[5] = -((rsin(gDmVars[6]) * 272) >> 12);
        SMOOTH_SLIDE(13, 0, gSprites[2].y);
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
        GsSortSprite(&gSprites[3], &gOt3[gActiveBuffer], 0);
        SMOOTH_SLIDE(14, 0, gDmVars[5]);
        for (i = 0; i < 2; i++) {
            DrawBand(gNewGameBands, i);
            GsSortSprite(&gSprites[8], &gOt3[gActiveBuffer], 1);
            GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
        }
        SMOOTH_SLIDE_END();
        DrawBand(gNewGameBands, 2);
        break;
    case 4:
        gDmVars[4] = 0;
        gSprites[9].y = gSprites[8].y = -0x78;
        gDmSteps[0]++;
    case 5:
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
        GsSortSprite(&gSprites[3], &gOt3[gActiveBuffer], 0);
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
        Dlg_DrawPages(gNewGameTownText, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
        GsSortSprite(&gSprites[3], &gOt3[gActiveBuffer], 0);
        if (gDlgWork.unk18 == -1) {
            gDmSteps[0]++;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 9:
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
        GsSortSprite(&gSprites[3], &gOt3[gActiveBuffer], 0);
        if (gFade.unk6 == 0) {
            gDmSteps[0]++;
        }
        break;
    case 10:
        Portrait_Load(0);
        Tim_LoadBackground(8);
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 11:
        if (gFade.unk6 == 0) {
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
        Dlg_DrawPages(gNewGameGreetingText, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x30);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgWork.unk18 == -1) {
            gDmSteps[0]++;
        }
        break;
    case 18:
        NameEntry_Reset();
        Sprite_Set(5, 1, 0x2C0, 0, 0x1000000, 0x10, 0x18, 0x80, 0xB8, 0, 0, 0x2C0, 0x1F1);
        base = PS1_ADDR(0x80160000);
        i = ((s32 *)(base + 4))[14];
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x2C0, 0, 0x2C0, 0x1F1);
        DrawSync(0);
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
        i = (rsin(gDmVars[7]) * 198) >> 12;
        x = (rsin(gDmVars[7]) * 312) >> 12;
        WIDE_DO(i -= WIDE_COLUMNS * (198 - i) / 198; x -= WIDE_COLUMNS * (312 - x) / 312;);
        NameEntry_Run(0, x - 0xA0, 0x18, i - 0xA0, 0xA8);
        SMOOTH_PULSE(9, 0);
        GsSortBoxFill(&gBoxes[2], &gOt3[gActiveBuffer], 0);
        gSprites[5].x = i - 0x156;
        SMOOTH_SLIDE(12, i, 0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 0);
        SMOOTH_SLIDE_END();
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
                gSave[0].unk200[i] = 0;
            }
            for (i = 0; i < NAME_LEN; i++) {
                gSave[0].unk200[i] = gPlayerNameCodes[i];
            }
            memcpy(gSaveTitleName, &BLANK_TEXT, sizeof(BLANK_TEXT));
            strcpy(gSaveTitleName, gPlayerNameString.s);
            printf(gNewGameNameFormat, gSaveTitleName);
            {
                s32 *q = &gSession[0].unk40 - 0x10; /* US 0x80086360 */

                q[0x11] = gPlayerNameSums[0];
                q[0x12] = gPlayerNameSums[1];
            }
        }
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 0);
        SMOOTH_PULSE(9, 0);
        GsSortBoxFill(&gBoxes[2], &gOt3[gActiveBuffer], 0);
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
        i = (rsin(gDmVars[7]) * 214) >> 12;
        x = (rsin(gDmVars[7]) * 328) >> 12;
        WIDE_DO(i -= WIDE_COLUMNS * (214 - i) / 214; x -= WIDE_COLUMNS * (328 - x) / 328;);
        NameEntry_Run(0, x - 0xB0, 0x18, i - 0xB0, 0xA8);
        SMOOTH_PULSE(9, 0);
        GsSortBoxFill(&gBoxes[2], &gOt3[gActiveBuffer], 0);
        gSprites[5].x = i - 0x166;
        SMOOTH_SLIDE(12, i, 0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 0);
        SMOOTH_SLIDE_END();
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
        Dlg_DrawPages(gNewGameAfterNameText, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x30);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgWork.unk18 == -1) {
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
        if (gFade.unk6 == 0) {
            Snd_PauseBgm(0);
            gDmSteps[0]++;
        }
        break;
    case 28:
        Portrait_Load(4);
        Tim_LoadBackground(9);
        WIDE_DO(Wide_KeepField(););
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
        gModelRots[0].vx = -0x20;
        gModelRots[0].vy = 0x960;
        gModelRots[0].vz = 0x800;
        gModelCoords[0].coord.t[0] = -0x80;
        gModelCoords[0].coord.t[1] = 0x1A0;
        gModelCoords[0].coord.t[2] = 0x600;
        gDmSteps[0]++;
    case 29:
        Model_Draw(0, 0);
        if (gFade.unk6 == 0) {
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
        gTpagePackets[0].len = 1;
        gTpagePackets[0].code = 0xE1000000;
        gTpagePackets[1].len = 1;
        gTpagePackets[1].code = 0xE1000000;
        gDmSteps[0]++;
    case 33:
        Model_Draw(0, 0);
        Dlg_DrawPages(gNewGameDragonText, 8, 0xB0);
        Dlg_DrawPageIcon(4);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        AddPrim(gOt0[gActiveBuffer].org + 4, &gTpagePackets[gActiveBuffer]);
        if (gDlgWork.unk18 == -1) {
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
        gNewGameQuestionState[0] = 0;
        gNewGameQuestionState[1] = 0;
        gDmSteps[0]++;
    case 37:
        Model_Draw(0, 0);
        switch (gNewGameQuestionState[0]) {
        case 0:
            Dlg_Reset();
            Menu_ResetChoiceBox(0);
            gNewGameChoice = 0;
            gNewGameQuestionState[0]++;
        case 1:
            Dlg_DrawPages(gNewGameQuestions[gNewGameQuestionState[1]], 8, 0xB0);
            Dlg_DrawPageIcon(4);
            if (gDlgWork.unk18 == -1) {
                if (gChoiceBox.unk8 != 0) {
                    if (gNewGameQuestionState[1] < 4 && (gPadRepeat & 0x5000)) {
                        Snd_PlaySe(0);
                        gNewGameChoice++;
                    }
                    gNewGameChoice &= 1;
                    if (gPadPressed & PAD_OK) {
                        if (gNewGameChoice == 0) {
                            Snd_PlaySe(1);
                            gNewGameQuestionState[0] = 2;
                        } else {
                            Snd_PlaySe(1);
                            gNewGameQuestionState[0] = 0;
                            gNewGameQuestionState[1]++;
                        }
                        break;
                    } else if (gPadPressed & PAD_BACK) {
                        if (gNewGameQuestionState[1] < 4) {
                            Snd_PlaySe(4);
                            gNewGameQuestionState[0] = 0;
                            gNewGameQuestionState[1]++;
                            break;
                        }
                    }
                }
                n = 1;
                if (gNewGameQuestionState[1] < 4) {
                    n = 2;
                }
                Menu_DrawChoiceBox(gNewGameChoice, gDmChoiceLabelRows[gNewGameQuestionState[1]], n);
            }
            break;
        case 2:
            Dlg_Reset();
            gNewGameQuestionState[0]++;
        case 3:
            Dlg_DrawPages(gNewGameAnswers[gNewGameQuestionState[1]], 8, 0xB0);
            Dlg_DrawPageIcon(4);
            if (gDlgWork.unk18 == -1) {
                gDmSteps[0]++;
            }
            break;
        default:
            gDmSteps[0]++;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x38);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        AddPrim(gOt0[gActiveBuffer].org + 4, &gTpagePackets[gActiveBuffer]);
        break;
    case 38:
        gOptions = gOptionSets[0];
        gSave[0].unk320[0].unk3A = 0xA0;
        gSave[0].unk320[0].unk46 = 0xB8;
        gSave[0].unk320[0].attacks = 4;
        gSave[0].unk320[0].battleSpecies = 0;
        gSave[0].unk320[0].battleForm = 1;
        gSave[0].unk320[0].type = 1;
        gSave[0].unk320[0].unk64 = 0x14;
        gSave[0].unk320[0].unk62 = 0x28;
        gSave[0].unk320[0].gear[0].unk0 = 2;
        gSave[0].unk320[0].gear[0].unk1 = 0xA;
        gSave[0].unk320[0].gear[0].unk3 = 6;
        gSave[0].unk320[0].gear[0].unk4 = 0;
        gSave[0].unk320[0].gear[0].unk5 = 3;
        gSave[0].unk320[0].gear[1].unk0 = 2;
        gSave[0].unk320[0].gear[1].unk1 = 0x50;
        gSave[0].unk320[0].gear[1].unk3 = 2;
        gSave[0].unk320[0].gear[1].unk4 = 0;
        gSave[0].unk320[0].gear[1].unk5 = 3;
        gSave[1].unk320[0].unk3A = 0x1A4;
        gSave[1].unk320[0].unk46 = 0x1B8;
        gSave[1].unk320[0].attacks = 0x63;
        gSave[1].unk320[0].battleSpecies = 0;
        gSave[1].unk320[0].battleForm = 5;
        gSave[1].unk320[0].type = 0;
        gSave[1].unk320[0].unk64 = 0x22;
        gSave[1].unk320[0].unk62 = 0x19;
        gSave[1].unk320[0].gear[0].unk0 = 0x38;
        gSave[1].unk320[0].gear[0].unk1 = 0xA;
        gSave[1].unk320[0].gear[0].unk3 = 4;
        gSave[1].unk320[0].gear[0].unk4 = 2;
        gSave[1].unk320[0].gear[0].unk5 = 3;
        gSave[1].unk320[0].gear[1].unk0 = 0x24;
        gSave[1].unk320[0].gear[1].unk1 = 0x50;
        gSave[1].unk320[0].gear[1].unk3 = 4;
        gSave[1].unk320[0].gear[1].unk4 = 2;
        gSave[1].unk320[0].gear[1].unk5 = 3;
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gDmSteps[0]++;
    case 39:
        Model_Draw(0, 0);
        Dlg_DrawPages(gNewGameAnswers[gNewGameQuestionState[1]], 8, 0xB0);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, gDmVars[2], 0x38);
        GsSortPoly((GsSPRITE *)&gDlgWindow, &gOt0[gActiveBuffer], 4);
        AddPrim(gOt0[gActiveBuffer].org + 4, &gTpagePackets[gActiveBuffer]);
        if (gFade.unk6 == 0) {
            Snd_PauseBgm(0);
            gDmSteps[0]++;
        }
        break;
    case 40:
        gNowLoading = 1;
        gBattleSetup.unk0 = 1;
        gBattleSetup.unk2 = 0;
        gBattleSetup.unk4 = 0;
        gBattleSetup.unk6 = 1;
        gBattleSetup.unk8[0] = 0;
        gBattleSetup.unk8[1] = 0;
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
        printf(gNewGameBattleDebugText);
        gStoryState.w = 0x10002;
        break;
    }
    /* The field before the battle goes on in the sides. */
    WIDE_DO(if (gDmSteps[0] >= 29 && gDmSteps[0] < 0x28) {
        Wide_KeptScene();
    });
    if (gDmSteps[0] < 0x28) {
        SMOOTH_SLIDE(15, 0, gSprites[8].y);
        for (i = 0; i < 2; i++) {
            GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
        }
        SMOOTH_SLIDE_END();
    }
}

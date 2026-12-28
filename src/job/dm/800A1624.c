#include "dm.h"
#include "smooth.h"

/* JP (JP disc): the save is smaller (0xD80 bytes), the text rows have other
   lengths and glyphs 12 pixels wide, the pad masks are other, and there is no
   pause flag. States 10, 12, 14 and 16 draw the panels in the state. On US the
   panels are drawn after the switch, and gLoadGameMessage[2] and
   gLoadGameMessage[3] select them. */
#ifdef VERSION_JP
#define SAVE_SIZE 0xD80
#define SAVE_TAG 0xD73
#define NAME_OFFSET 0x24
#define NAME_SIZE 0x10
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define BLANK_TEXT gBlankNameString /* JP has one copy of this text, US has two */
#define GLYPH_W 12
#define ROW_X 0x80
#define ASK_X 0x34
#define DRAW_STATE gDmSteps[0]
#else
#define SAVE_SIZE 0x1000
#define SAVE_TAG 0xFE3
#define NAME_OFFSET 0x1A
#define NAME_SIZE 20
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define BLANK_TEXT gBlankSaveTitle
#define GLYPH_W 8
#define ROW_X 0x78
#define ASK_X 0x38
#define DRAW_STATE gLoadGameDrawStep
#endif

s32 Card_Sync(void);
void Card_Update(CardRequest arg0);
void printf(char *, ...);
s32 strncmp(void *, char *, s32);
void strcpy(char *, void *);
void *memcpy(void *dst, const void *src, u32 n);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Mem_Clear(void *, s32);
void Snd_PlaySe(s32);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void Title_DrawItemFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void LoadGame_DrawSaveInfo(s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void GsSortSprite(void *, GsOT *, s32);
void GsSortBoxFill(void *, GsOT *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A1624 (JOB/DM.X) */
void LoadGame_Run(void) {
    s32 i;
    s32 j;
    s32 port;
    s32 n;
    u8 sum;
    u8 b;
    s32 m;
    s32 x;
    s32 c;
    s16 *tbl;
    u8 *p;

    SMOOTH_SCENE();
    if (gDmModeState.s.unk2 != 0) {
        for (i = 14; i >= 0; i--) {
            gDmVars[i] = 0;
        }
        gDmSteps[0] = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Mem_Clear(&gSave[0], SAVE_SIZE);
        Mem_Clear(&gSave[1], SAVE_SIZE);
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gSession[0].unk40 = 0;
        gDmModeState.s.unk2 = 0;
    }
    port = 0;
    switch (gDmSteps[0]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        gDmSteps[0]++;
    case 1:
        if (Card_Sync() == -1) {
            gCardPort[port].unk20[0] = 0;
            gCardRequest.unk0 = port;
            gDmSteps[0]++;
        }
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
        break;
    case 2:
        Card_Update(gCardRequest);
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
        if (gCardPort[port].unk20[0] != 0) {
            gDmSteps[0]++;
        }
        break;
    case 3:
        gLoadGamePollCount = 0;
        gLoadGameReadRetried = 0;
        gDmSteps[0]++;
    case 4:
        Card_Update(gCardRequest);
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk20[2] != 0) {
            gLoadGameMessage[0] = 0;
            gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
        } else if (gCardPort[port].unk0 == 1 && gCardPort[port].unk18 == 0) {
            gLoadGameMessage[0] = 1;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else if (gCardPort[port].unk0 == 2) {
            gLoadGameMessage[0] = 2;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else if (gCardPort[port].unk4 == 4) {
            gLoadGameMessage[0] = 3;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else {
            gDmSteps[0]++;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
        }
        break;
    case 5:
        j = 0;
        gCardRequest.unk0 = port;
        for (i = 0; i < gCardPort[port].unk18; i++) {
            if (strncmp(&gCardDir[port][i], gSaveFilePrefix, 12) == 0) {
                gCardFileDirIndex[port][j] = i;
                j++;
            }
        }
        gDmVars[3] = j;
        gDmVars[1] = 0;
        gDmVars[2] = 0;
        gDmSteps[0]++;
    case 6:
        if (gDmVars[3] == 0) {
            Card_Update(gCardRequest);
            if (gLoadGamePollCount < 4) {
                printf(gLoadGamePollFormat, gLoadGamePollCount);
                gCardPort[port].unk1C = 5;
                gDmSteps[0] = 4;
                gLoadGameMessage[0] = 0;
                gLoadGameMessage[1] = 0;
                gLoadGamePollCount++;
            } else {
                gLoadGameMessage[0] = 3;
                gLoadGameMessage[1] = 1;
            }
            if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
                gDmSteps[0] = 3;
            }
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                gDmSteps[0] = 0x14;
            }
            break;
        }
        gDmSteps[0]++;
    case 7:
        gCardRequest.unk0 = port;
        strcpy(gCardRequest.unk4, &gCardDir[port][gCardFileDirIndex[port][gDmVars[1]]]);
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardRequest.unk20 = (u8 *)&gCardFileInfo[port][gDmVars[1]];
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8 = 8;
        gDmSteps[0]++;
    case 8:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8) {
        case 0:
            if (++gDmVars[1] >= gDmVars[3]) {
                gDmSteps[0]++;
            } else {
                gDmSteps[0] = 7;
            }
            break;
        case 8:
            break;
        default:
            if (gLoadGameReadRetried == 0) {
                gLoadGameReadRetried = 1;
                gDmSteps[0] = 4;
            } else {
                gDmSteps[0] = 0x11;
            }
            break;
        }
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        break;
    case 9:
        gDmVars[0] = 0;
        gDmVars[1] = 0;
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        gDmSteps[0]++;
    case 10:
        Card_Update(gCardRequest);
        Menu_MoveListCursor(6, gPadRepeat, gDmVars[3], &gDmVars[0], &gDmVars[1]);
        gLoadGameMessage[0] = 5;
        gLoadGameMessage[1] = 0;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifndef VERSION_JP
        gLoadGameMessage[2] = 1;
        gLoadGameMessage[3] = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x40, 0x40, 0x40);
        i = 2;
        SMOOTH_PULSE(13, 0);
        GsSortBoxFill(&gBoxes[i], &gOt0[gActiveBuffer], 4);
        m = gDmVars[3] - gDmVars[1];
        n = 6;
        if (m < 7) {
            n = m;
        }
        for (j = gDmVars[1]; j < gDmVars[1] + n; j++) {
            for (i = 0; i < 6; i++) {
                Text_DrawGlyph(gCardFileInfo[0][port * 15 + j].unk0[i], i * 12 + 0x20, (j - gDmVars[1]) * 16 + 0x70, 3);
            }
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(gCardSlotLabel[i], i * 8 + 0x30, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].u = gDigitUv[1].unk0;
        gSprites[0].v = gDigitUv[1].unk2;
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
        if (gDmVars[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        if (gDmVars[1] + 6 <= gDmVars[3] - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        Box_Set(1, 0x50000000, -0x80, -0x78, 0x48, 0x10, 0x96, 0x32, 0);
        i = 1;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].y = gDmVars[0] * 16 - 8;
        gBoxes[i].r = c;
        gBoxes[i].g = c;
        gBoxes[i].b = c;
        SMOOTH_PULSE(12, gDmVars[0]);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        if (gPadPressed & PAD_OK) {
            Snd_PlaySe(1);
            gDmSteps[0]++;
        } else if (gPadPressed & PAD_BACK) {
            Snd_PlaySe(4);
            gDmSteps[0] = 0x14;
        }
        break;
    case 11:
#ifndef VERSION_JP
        gLoadGameMessage[3] = 0;
#endif
        gDmSteps[0]++;
    case 12:
        Card_Update(gCardRequest);
        gLoadGameMessage[0] = 6;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 2;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x96, 0x32, 0);
        i = 2;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].r = c;
        gBoxes[i].g = c;
        gBoxes[i].b = c;
        SMOOTH_PULSE(13, 0);
        GsSortBoxFill(&gBoxes[i], &gOt0[gActiveBuffer], 4);
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        if (gPadPressed & PAD_OK) {
            Snd_PlaySe(1);
            gDmSteps[0]++;
        } else if (gPadPressed & PAD_BACK) {
            Snd_PlaySe(4);
            gDmSteps[0] = 10;
        }
        break;
    case 13:
        gCardRequest.unk0 = port;
        strcpy(gCardRequest.unk4, &gCardDir[port][gCardFileDirIndex[port][gDmVars[0] + gDmVars[1]]]);
        gCardRequest.unk20 = (u8 *)gSave;
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = SAVE_SIZE;
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8 = 8;
        gDmSteps[0]++;
    case 14:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8) {
        case 0:
            strcpy(gSession[0].unk4C, &gCardDir[port][gCardFileDirIndex[port][gDmVars[0] + gDmVars[1]]]);
            memcpy(gSaveTitleName, &BLANK_TEXT, sizeof(BLANK_TEXT));
            for (i = 0; i < NAME_SIZE; i++) {
                gSaveTitleName[0][i] = gSave[0].title[i + NAME_OFFSET];
            }
            printf(gLoadFirstFileFormat, gSession[0].unk4C);
            printf(gLoadFirstNameFormat, gSaveTitleName);
            sum = 0;
            p = gSave[0].magic;
            for (i = 0; i < gCardRequest.unk28 - 1; i++) {
                sum += *p++;
            }
            b = *p;
            printf(gLoadFirstSumFormat, sum, b);
            if (sum == b) {
                gDmSteps[0] = 0x64;
            } else {
                gDmSteps[0] = 0xF;
            }
            break;
        case 8:
            break;
        default:
            printf(gLoadFirstErrorText);
            gDmSteps[0] = 0xF;
            break;
        }
        gLoadGameMessage[0] = 7;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        SMOOTH_PULSE(13, 0);
        GsSortBoxFill(&gBoxes[i], &gOt0[gActiveBuffer], 4);
#endif
        break;
    case 15:
        gCardRequest.unk0 = port;
        strcpy(gCardRequest.unk4, &gCardDir[port][gCardFileDirIndex[port][gDmVars[0] + gDmVars[1]]]);
        gCardRequest.unk20 = (u8 *)gSave;
        gCardRequest.unk28 = SAVE_SIZE;
        gCardRequest.unk24 = 0;
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8 = 8;
        gDmSteps[0]++;
    case 16:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8) {
        case 0:
            strcpy(gSession[0].unk4C, &gCardDir[port][gCardFileDirIndex[port][gDmVars[0] + gDmVars[1]]]);
            memcpy(gSaveTitleName, &BLANK_TEXT, sizeof(BLANK_TEXT));
            for (i = 0; i < NAME_SIZE; i++) {
                gSaveTitleName[0][i] = gSave[0].title[i + NAME_OFFSET];
            }
            printf(gLoadSecondFileFormat, gSession[0].unk4C);
            printf(gLoadSecondNameFormat, gSaveTitleName);
            sum = 0;
            p = gSave[0].magic;
            for (i = 0; i < gCardRequest.unk28 - 1; i++) {
                sum += *p++;
            }
            b = *p;
            printf(gLoadSecondSumFormat, sum, b);
            if (sum == b) {
                gDmSteps[0] = 0x64;
            } else {
                gDmSteps[0] = 0x11;
            }
            break;
        case 8:
            gLoadGameMessage[0] = 7;
            gLoadGameMessage[1] = 0;
            break;
        default:
            printf(gLoadSecondErrorText);
            gDmSteps[0] = 0x11;
            break;
        }
#ifndef VERSION_JP
        gLoadGameMessage[2] = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        SMOOTH_PULSE(13, 0);
        GsSortBoxFill(&gBoxes[i], &gOt0[gActiveBuffer], 4);
#endif
        break;
    case 17:
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        gLoadGameMessage[0] = 4;
        gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        if (gPadPressed & (PAD_OK | PAD_BACK)) {
            gDmSteps[0] = 0x14;
        }
        break;
    case 20:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[0]++;
    case 21:
#ifndef VERSION_JP
        if (gFade.unk6 != 0 || gPadPaused != 0) {
#else
        if (gFade.unk6 != 0) {
#endif
            break;
        }
        gDmSteps[0]++;
        break;
    case 22:
        gDmModeState.w = 0x10007;
        break;
    case 100:
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 101:
        if (gFade.unk6 != 0) {
            break;
        }
        gNowLoading = 1;
        gDmSteps[0]++;
        break;
    default:
        gOptions = gSave[0].unkFE7;
        gSoundOptions = gSave[0].unkFE3;
        gMode.w = gModeWordStory;
        break;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    Title_DrawItemFrame(1, 0x20, 0x28, gTitleItemRects[6]);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, gTitleItemRects[2], gTitleItemRects[3], gTitleItemRects[4], gTitleItemRects[5], 0x3A0, 0x1E0);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    tbl = gLoadGameTexts[gLoadGameMessage[0]];
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < MSG_LEN; i++) {
            Text_DrawGlyph((&tbl[i])[j * MSG_LEN], i * GLYPH_W + ROW_X, j * 16 + 0x20, 0x20001);
        }
    }
    if (gLoadGameMessage[1] == 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < HELP_LEN; i++) {
                Text_DrawGlyph(gLoadGameKeepCardText[j][i], i * GLYPH_W + ROW_X, j * 16 + 0x58, 0x20001);
            }
        }
    }
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gLoadGameDrawStep = gDmSteps[0];
    }
#endif
    if (DRAW_STATE >= 11 && DRAW_STATE != 0x11 && DRAW_STATE != 0x14 && DRAW_STATE != 0x15 && DRAW_STATE != 0x16) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < ASK_LEN; i++) {
                Text_DrawGlyph(gLoadGameSaveHelpText[j][i], i * GLYPH_W + ASK_X, j * 16 + 0xC0, 0x20001);
            }
        }
    }
#ifndef VERSION_JP
    if (gLoadGameMessage[2] != 0) {
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        if (gLoadGameMessage[2] == i) {
            x = gFrameCount * 8;
            j = x & 0xFF;
            if (x & 0x80) {
                c = 0x11F - j;
            } else {
                c = j + 0x20;
            }
            gBoxes[i].r = c;
            gBoxes[i].g = c;
            gBoxes[i].b = c;
        }
        SMOOTH_PULSE(13, 0);
        GsSortBoxFill(&gBoxes[i], &gOt0[gActiveBuffer], 4);
    }
    if (gLoadGameMessage[3] != 0) {
        m = gDmVars[3] - gDmVars[1];
        n = 6;
        if (m < 7) {
            n = m;
        }
        for (j = gDmVars[1]; j < gDmVars[1] + n; j++) {
            for (i = 0; i < 10; i++) {
                Text_DrawGlyph(gCardFileInfo[port][j].unk0[i], i * 8 + 0x18, (j - gDmVars[1]) * 16 + 0x70, 3);
            }
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(gCardSlotLabel[i], i * 8 + 0x28, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].u = gDigitUv[1].unk0;
        gSprites[0].v = gDigitUv[1].unk2;
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
        if (gDmVars[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        if (gDmVars[1] + 6 <= gDmVars[3] - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        Box_Set(1, 0x50000000, -0x8C, -0x78, 0x58, 0x10, 0x96, 0x32, 0);
        i = 1;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].y = gDmVars[0] * 16 - 8;
        gBoxes[i].r = c;
        gBoxes[i].g = c;
        gBoxes[i].b = c;
        SMOOTH_PULSE(12, gDmVars[0]);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
    }
#endif
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}

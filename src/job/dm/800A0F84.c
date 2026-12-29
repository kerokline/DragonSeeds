#include "dm.h"
#include "smooth.h"

/* JP (JP disc) reads other button bits. */
#ifdef VERSION_JP
#define BTN_A 0x20
#define BTN_B 0x40
#else
#define BTN_A 0x40
#define BTN_B 0x10
#endif

s32 Card_Sync(void);
void Card_Update(CardRequest arg0);
s32 Card_CountBlocks(s32 count, CardDirEntry *p);
void printf(char *, ...);
s32 strncmp(void *, char *, s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32);
void Title_DrawItemFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void GsSortSprite(GsSPRITE *, GsOT *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A0F84 (JOB/DM.X) */
void NewGame_CheckCard(void) {
    s32 i;
    s32 j;
    s16 *text;
    s32 y;
    s32 k;
    u8 *p;

    SMOOTH_SCENE();
    if (gDmModeState.s.unk2 != 0) {
        gNewGameCardResult = 0;
        gDmVars[2] = 0;
        for (i = 3; i >= 0; i--) {
            gDmSteps[i] = 0;
        }
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gDmModeState.s.unk2 = 0;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    switch (gDmSteps[1]) {
    case 0:
        gDmSteps[1]++;
    case 1:
        if (Card_Sync() == -1) {
            gCardPort[0].unk20[0] = 0;
            gCardRequest.unk0 = 0;
            gDmSteps[1]++;
        }
        break;
    case 2:
        Card_Update(gCardRequest);
        if (gCardPort[0].unk20[0] != 0) {
            gDmSteps[1]++;
        }
        break;
    case 3:
        Card_Update(gCardRequest);
        if (gCardPort[0].unk0 != 3 && gCardPort[0].unk20[2] == 0) {
            if (gCardPort[0].unk0 == 1 && gCardPort[0].unk18 == 0) {
                gDmVars[2] = gCardPort[0].unk0;
                gDmSteps[1]++;
            } else if (gCardPort[0].unk0 == 2) {
                gDmVars[2] = 1;
                gDmSteps[1]++;
            } else if (gCardPort[0].unk4 != 4) {
                k = Card_CountBlocks(gCardPort[0].unk18, gCardDir[0]);
                printf(gCardBlocksFormat, k);
                if (k >= 15) {
                    j = 0;
                    gDmVars[2] = 1;
                    for (i = 0; i < gCardPort[0].unk18; i++) {
                        if (strncmp(&gCardDir[0][i], gSaveFilePrefix, 12) == 0) {
                            j++;
                        }
                    }
#ifdef VERSION_JP
                    /* JP has one result text and no debug prints here. */
                    if (j > 0) {
                        gNewGameCardResult = 1;
                    }
#else
                    if (j > 0) {
                        gNewGameCardResult = 2;
                        printf(gCardHasSaveDebugText);
                    } else {
                        gNewGameCardResult = 1;
                        printf(gCardFullDebugText);
                    }
#endif
                    gDmSteps[1]++;
                } else {
                    gDmVars[2] = 0;
                    gDmSteps[1]++;
                }
            } else {
                gDmVars[2] = 0;
                gDmSteps[1]++;
            }
        }
        break;
    case 4:
        if (gDmVars[2] == 0) {
            gNowLoading = 1;
            gMode.w = gModeWordStory;
            break;
        }
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
        goto wait;
    case 6:
        gDmSteps[1]++;
    case 7:
        if (gPadPressed & BTN_A) {
            gDmVars[3] = 0;
            Snd_PlaySe(1);
            gDmSteps[1]++;
        } else if (gPadPressed & BTN_B) {
            gDmVars[3] = 1;
            Snd_PlaySe(4);
            gDmSteps[1]++;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 5:
    case 9:
    wait:
        if (gFade.unk6 == 0) {
            gDmSteps[1]++;
        }
        break;
    default:
        if (gDmVars[3] == 0) {
            gNowLoading = 1;
            gMode.w = gModeWordStory;
        } else {
            gDmModeState.w = 0x10007;
        }
        break;
    }
    p = gTitleItemRects;
    Title_DrawItemFrame(1, 0x20, 0x28, p[0xE]);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, p[0xA], p[0xB], p[0xC], p[0xD], 0x3A0, 0x1E0);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    /* JP draws 19 wider glyphs in each row from one of two texts, and 8
       glyphs in the last line. */
    if (gNewGameCardResult == 0) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 19; i++) {
                Text_DrawGlyph(gNewGameCardText_jp[j][i], i * 14 + 0x18, j * 16 + 0x70, 0x20001);
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 19; i++) {
                Text_DrawGlyph(gNewGameHasSaveText_jp[j][i], i * 14 + 0x18, j * 16 + 0x70, 0x20001);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        Text_DrawGlyph(gNewGameYesNoText[i], i * 14 + 0xB0, 0xC0, 0x20001);
    }
#else
    text = gNewGameCardTexts[gNewGameCardResult];
    for (j = 0; j < 4; j++) {
        y = j * 16 + 0x70;
        k = j * 0x24;
        for (i = 0; i < 0x24; i++) {
            Text_DrawGlyph((&text[i])[k], i * 8 + 0x10, y, 0x20001);
        }
    }
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(gNewGameYesNoText[i], i * 8 + 0xB0, 0xC0, 0x20001);
    }
#endif
}

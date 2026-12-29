/* Duel_Result, JOB/VM.X US 0x800A45D0. */
#include "vm.h"
#include "smooth.h"

/* JP (JP disc) has shorter names, so the save block and its records are
   smaller. The text rows have 13 glyphs, 12 pixels wide. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define PAD_OK 0x40
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#endif

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
s32 rsin(s32 arg0);
void Duel_DrawPrize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dragon_DrawName(s32 arg0, s32 arg1);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#define R(p) gSave[p].unk320[gVmWager[p].unk8]

#define BUMP(p, f)            \
    R(p).f++;                 \
    if (R(p).f >= 10000) {    \
        R(p).f = 9999;        \
    }

#define DRAW_PRIZE()                                                                       \
    {                                                                                      \
        s32 x = ((rsin(gDuelResultVars[1]) * 0x50) >> 12) + 0x50;                    \
        j = (gDuelWinner + 1) & 1;                                                          \
        SMOOTH_SLIDE(18, x, 0);                                                             \
        Duel_DrawPrize(gVmWager[j].unk0, gVmWager[j].unk4, x, 0);                           \
        SMOOTH_SLIDE_END();                                                                 \
    }

#define BOX(n, dx, clutY)                                                                  \
    Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[n].x + (dx), gMenuButtons[n].y, \
                  gMenuButtons[n].w, gMenuButtons[n].h, gMenuButtons[n].u,              \
                  gMenuButtons[n].v, 0x3B0, clutY)

/* US 0x800A45D0 (JOB/VM.X) */
void Duel_Result(void) {
    s32 i;
    s32 j;
    s32 show;
    s32 k;

    if (gVmStep.s.unk2 != 0) {
        BUMP(0, unk2C[0]);
        BUMP(1, unk2C[0]);
        switch (gBattleCtx[6]) {
        case 0:
            BUMP(0, unk2C[1]);
            BUMP(1, unk2C[2]);
            if (gBattleCtx[9] == 1) {
                BUMP(0, unk2C[3]);
            }
            gDuelResultVars[1] = 0x400;
            gDuelWinner = 0;
            break;
        case 1:
            BUMP(0, unk2C[2]);
            BUMP(1, unk2C[1]);
            if (gBattleCtx[8] == 1) {
                BUMP(1, unk2C[3]);
            }
            gDuelResultVars[1] = 0xC00;
            gDuelWinner = 1;
            break;
        default:
            R(0).unk2C[4]++;
            gDuelWinner = 2;
            if (R(0).unk2C[4] >= 10000) {
                R(0).unk2C[4] = 9999;
            }
            BUMP(1, unk2C[4]);
            break;
        }
        gDuelLoserBroke = 0;
        if (gDuelWinner != 2) {
            k = (gDuelWinner + 1) & 1;
            switch (gVmWager[k].unk0) {
            case 0:
                if (gSave[gDuelWinner].unk239[gVmWager[k].unk4] < 200) {
                    gSave[gDuelWinner].unk239[gVmWager[k].unk4]++;
                }
                gSave[k].unk239[gVmWager[k].unk4]--;
                break;
            case 1:
                if (gSave[gDuelWinner].unk29D[gVmWager[k].unk4] < 200) {
                    gSave[gDuelWinner].unk29D[gVmWager[k].unk4]++;
                }
                gSave[k].unk29D[gVmWager[k].unk4]--;
                break;
            default:
                gSave[gDuelWinner].unk224 += gVmWager[k].unk4;
                if (gSave[gDuelWinner].unk224 > 99999999) {
                    gSave[gDuelWinner].unk224 = 99999999;
                }
                gSave[k].unk224 -= gVmWager[k].unk4;
                break;
            }
            k = (gDuelWinner + 1) & 1;
            if (gSave[k].unk224 < 100) {
                i = 0;
                for (j = 0; j < 78; j++) {
                    if (gSave[k].unk29D[j] != 0) {
                        i = 1;
                        break;
                    }
                }
                if (i == 0) {
                    for (j = 0; j < 100; j++) {
                        if (gSave[k].unk239[j] != 0) {
                            i = 1;
                            break;
                        }
                    }
                }
                if (i == 0) {
                    gDuelLoserBroke = 1;
                }
            }
        }
        gVmSubStep.unk4 = 0;
        gVmStep.s.unk2 = 0;
    }
    show = 0;
    switch (gVmSubStep.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gVmSubStep.unk4++;
    case 1:
        if (gDuelWinner != 2) {
            DRAW_PRIZE();
        } else {
            show |= 1;
        }
        if (gFade.unk6 == 0) {
            if (gDuelWinner == 2) {
                gVmSubStep.unk4 = 4;
            } else {
                gVmSubStep.unk4++;
            }
        }
        break;
    case 2:
        gVmSubStep.unk8 = 0;
        gVmSubStep.unk4++;
    case 3:
        switch (gVmSubStep.unk8) {
        case 2:
            gDuelResultVars[2] = 0;
            gVmSubStep.unk8++;
        case 3:
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                gDuelResultVars[1] = (gDuelResultVars[1] + 0x40) & 0xFFF;
                gDuelResultVars[2] += 0x40;
            }
            if (gDuelResultVars[2] >= 0x800) {
                gVmSubStep.unk8++;
            }
            break;
        case 4:
            j = (gDuelWinner + 1) & 1;
            Snd_PlaySe(gVmWager[j].unk0 != 2 ? 10 : 9);
        case 0:
            gDuelResultVars[2] = 0;
            gVmSubStep.unk8++;
        case 1:
        case 5:
            gDuelResultVars[2]++;
            if (gDuelResultVars[2] >= 0x20) {
                gVmSubStep.unk8++;
            }
            break;
        default:
            gVmSubStep.unk4++;
            break;
        }
        DRAW_PRIZE();
        break;
    case 4:
        if (gDuelLoserBroke != 0) {
            gDuelResultVars[0] = 1;
        } else {
            gDuelResultVars[0] = 0;
        }
        gVmSubStep.unk4++;
    case 5:
        show |= 1;
        if ((gPadPressed & 0x5000) || (gPad2Pressed & 0x5000)) {
            if (gDuelLoserBroke == 0) {
                Snd_PlaySe(0);
                gDuelResultVars[0] = (gDuelResultVars[0] + 1) & 1;
            }
        } else if ((gPadPressed & PAD_OK) || (gPad2Pressed & PAD_OK)) {
            Snd_PlaySe(1);
            gVmSubStep.unk4++;
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gVmSubStep.unk4++;
    case 7:
        show |= 1;
        if (gFade.unk6 == 0) {
            gVmSubStep.unk4++;
        }
        break;
    default:
        if (gDuelResultVars[0] == 0) {
            gVmStep.w = 0x10002;
        } else {
            gVmStep.w = 0x10004;
        }
        break;
    }
    switch (gDuelWinner) {
    case 0:
        i = 7;
        BOX(i, 0, 0x1E1);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        i = 8;
        BOX(i, 0xA0, 0x1E2);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        break;
    case 1:
        i = 8;
        BOX(i, 0, 0x1E2);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        i = 7;
        BOX(i, 0xA0, 0x1E1);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        break;
    default:
        i = 9;
        BOX(i, 0, 0x1E3);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        break;
    }
    Dragon_DrawName(0, gVmWager[0].unk8);
    Dragon_DrawName(1, gVmWager[1].unk8);
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        gMenuFrameTimer++;
    }
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    if (show & 1) {
        for (j = 0; j < 2; j++) {
            if (gDuelLoserBroke == 0 || j == 1) {
                if (j == gDuelResultVars[0]) {
                    Menu_DrawFrame(1, gMenuButtons[j + 4].x, gMenuButtons[j + 4].y,
                                  gMenuButtons[j + 4].tall);
                } else {
                    Menu_DrawFrame(0, gMenuButtons[j + 4].x, gMenuButtons[j + 4].y,
                                  gMenuButtons[j + 4].tall);
                }
                BOX(j + 4, 0, 0x1E0);
                if (j == gDuelResultVars[0]) {
                    gSprites[6].r = gSprites[6].g = gSprites[6].b = 0xA0;
                } else {
                    gSprites[6].r = gSprites[6].g = gSprites[6].b = 0x30;
                }
                GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
                Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[j + 4].x, gMenuButtons[j + 4].y,
                              gMenuButtons[j + 4].w, gMenuButtons[j + 4].h,
                              gMenuButtons[j + 4].u, gMenuButtons[j + 4].v, 0x3B0, 0x1E0);
                gSprites[6].r = gSprites[6].g = gSprites[6].b = 0x40;
                GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
            }
        }
        if (gDuelLoserBroke == 0) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < ROW_LEN; j++) {
                    Text_DrawGlyph(gDuelRematchText[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < ROW_LEN; j++) {
                    Text_DrawGlyph(gDuelEndText[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
                }
            }
        }
    }
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0x38, 0x3A0, 0x1E0);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite((u8 *)&gSprites[6] + 0x6C, &gOt3[gActiveBuffer], 1);
}

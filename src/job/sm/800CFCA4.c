#include "sm.h"

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Dlg_DrawNextIcon(void);
void Mem_Clear(void *arg0, s32 arg1);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
s32 Rng_Range(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawGlyphOt2(s16 arg0, PS1_PARAM(s16, s32) arg1, PS1_PARAM(s16, s32) arg2);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
void Dragon_DrawSummary(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawStatusPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawGearPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_CalcDamageEvasion(s32 arg0, s32 arg1);
void Biobank_DrawRemake(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* The grid has other places, name lengths and glyphs on JP. The status
 * button is triangle (0x10) on JP and circle (0x20) on US. */
#ifdef VERSION_JP
#define BC_CELL_X0 (-0x90)
#define BC_CELL_X1 (-0x38)
#define BC_NUM_GLYPH 0x2B
#define BC_NUM_X 0xE
#define BC_NAME_X 0x1E
#define BC_NAME_LEN 6
#define BC_GLYPH_W 12
#define BC_HELP_LEN 8
#define BC_HELP_V(col) ((col) * 0x10 - 0x50)
#define BC_HELP_Y 0x38
#define BC_PAD_STATUS 0x10
#else
#define BC_CELL_X0 (-0x98)
#define BC_CELL_X1 (-0x3C)
#define BC_NUM_GLYPH 0x5C0
#define BC_NUM_X 8
#define BC_NAME_X 0x14
#define BC_NAME_LEN 10
#define BC_GLYPH_W 8
#define BC_HELP_LEN 10
#define BC_HELP_V(col) (-0x30 - (col) * 0x10)
#define BC_HELP_Y 0x3A
#define BC_PAD_STATUS 0x20
#endif

/* US 0x800CFCA4 */
void Biobank_Cells(void) {
    u8 buf[sizeof(DragonRec)];
    Unk24 sp;
    s16 col;
    s16 row;
    s16 j;
    s32 k;

    if (gBiobankStep < 0) {
        if (gFade.unk6 != 0) {
            goto idle;
        }
        gBiobankStep &= 0x7FFFFFFF;
        gDlgText = gBiobankHelpText;
        gDlgLineDone = 0;
        gBiobankCellsReady = 0;
        gBiobankCursor = 0;
        gBiobankAction = 0;
        gRemakePhase = 0;
        gRemakeFrames = 0;
        gRemakeResult = 0;
        gChoiceFrames = 0;
#ifndef VERSION_JP
        gBiobankHelpFrames = 0;
        gBiobankHelpPage = 0;
#endif
    }
    if (gFade.unk6 != 0) {
        goto idle;
    }
    if (gDlgText == gBiobankHelpText && gBiobankCellsReady != 0 && gDlgLineDone == 1) {
#ifdef VERSION_JP
        if (gDlgTextState.unk10 > 0 || gDlgTextDone != 0) {
            Sprite_Init(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            sp.w = 0x10;
            sp.h = 0x10;
            sp.x = -0x98;
            sp.y = 0x48;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&sp, &gOt2[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        if (gDlgTextState.unk10 >= 2 || gDlgTextDone != 0) {
            sp.v = 0xC0;
            sp.y = 0x58;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&sp, &gOt2[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        }
#else
        if (gBiobankHelpPage == 0 && gDlgTextHasMore == 0) {
            gBiobankHelpFrames++;
        } else {
            gBiobankHelpFrames = 0;
        }
        if (gBiobankHelpFrames >= 0x39 || (gBiobankHelpPage == 0 && gDlgTextHasMore != 0)) {
            Sprite_Init(&sp, 0, 0x1C, 0xF0, 0xD0, 0x380, 0x1E4);
            sp.w = 0x10;
            sp.h = 0x10;
            /* The button is in the text: the cell 29 of the page. */
            sp.x = WIDE_TEXT_X(29, 0x50) - 0x98;
            sp.y = WIDE_TEXT_Y(29, 0x10) + 0x3A;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&sp, &gOt2[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        } else if (gBiobankHelpPage == 2 || gDlgTextDone != 0) {
            Sprite_Init(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            sp.w = 0x10;
            sp.h = 0x10;
            sp.x = -0x98;
            sp.y = 0x3A;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&sp, &gOt2[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        }
#endif
    }
    if (gBiobankCellsReady == 0) {
        gBiobankCellsReady = 1;
    }
    if (gDlgLineDone != 2) {
        if (gSprites[6].r == 0x80) {
            WIDE_ANCHOR(WIDE_LEFT);
            for (col = 0; col < 2; col++) {
                for (row = 0; row < 8; row++) {
                    gShopDlgWindow.x0 = col * 0x60 + BC_CELL_X0;
                    gShopDlgWindow.y0 = row * 0x12 - 0x60;
                    gShopDlgWindow.x1 = col * 0x60 + BC_CELL_X1;
                    gShopDlgWindow.y1 = row * 0x12 - 0x60;
                    gShopDlgWindow.x2 = col * 0x60 + BC_CELL_X0;
                    gShopDlgWindow.y2 = row * 0x12 - 0x50;
                    gShopDlgWindow.x3 = col * 0x60 + BC_CELL_X1;
                    gShopDlgWindow.y3 = row * 0x12 - 0x50;
                    Text_DrawGlyphOt2(row + col * 8 + BC_NUM_GLYPH, PS1_ARG(s16, col * 0x60 + BC_NUM_X),
                                      PS1_ARG(s16, row * 0x12 + 0x18));
                    if (gSave[0].unk320[col * 8 + row + 1].kind != 0) {
                        for (j = 0; j < BC_NAME_LEN; j++) {
                            if (gSave[0].unk320[col * 8 + row + 1].name[j] != 0) {
                                Text_DrawGlyphOt2(gSave[0].unk320[col * 8 + row + 1].name[j],
                                                  PS1_ARG(s16, col * 0x60 + BC_NAME_X + j * BC_GLYPH_W),
                                                  PS1_ARG(s16, row * 0x12 + 0x18));
                            }
                        }
                    }
                    if (col * 8 + row == gBiobankCursor) {
                        gShopDlgWindow.r0 = 0;
                        gShopDlgWindow.g0 = 0xF0;
                        gShopDlgWindow.b0 = 0xF0;
                        gShopDlgWindow.r1 = 0;
                        gShopDlgWindow.g1 = 0xF0;
                        gShopDlgWindow.b1 = 0xF0;
                        gShopDlgWindow.r2 = 0;
                        gShopDlgWindow.g2 = 0xF0;
                        gShopDlgWindow.b2 = 0xF0;
                        gShopDlgWindow.r3 = 0;
                        gShopDlgWindow.g3 = 0xF0;
                        gShopDlgWindow.b3 = 0xF0;
                    } else {
                        gShopDlgWindow.r0 = 0;
                        gShopDlgWindow.g0 = 0xA0;
                        gShopDlgWindow.b0 = 0xA0;
                        gShopDlgWindow.r1 = 0;
                        gShopDlgWindow.g1 = 0xA0;
                        gShopDlgWindow.b1 = 0xA0;
                        gShopDlgWindow.r2 = 0;
                        gShopDlgWindow.g2 = 0;
                        gShopDlgWindow.b2 = 0;
                        gShopDlgWindow.r3 = 0;
                        gShopDlgWindow.g3 = 0;
                        gShopDlgWindow.b3 = 0;
                    }
                    GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 1);
                }
            }
            WIDE_ANCHOR(WIDE_CENTER);
            if (gDlgText == gDlgEmptyLine && gRemakePhase == 0) {
                Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
                WIDE_ANCHOR(WIDE_LEFT);
                for (col = 0; col < 3; col++) {
                    for (row = 0; row < BC_HELP_LEN; row++) {
                        Text_DrawGlyph(gBiobankButtonLabels[col][row], row * BC_GLYPH_W + 0x2C, col * 0x10 + 0xB0, 0);
                    }
                }
                WIDE_ANCHOR(WIDE_CENTER);
                Sprite_Init(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
                sp.w = 0x10;
                sp.h = 0x10;
                sp.x = -0x80;
                for (col = 0; col < 3; col++) {
                    sp.v = BC_HELP_V(col);
                    sp.y = col * 0x10 + BC_HELP_Y;
                    WIDE_ANCHOR(WIDE_LEFT);
                    GsSortSprite(&sp, &gOt2[gActiveBuffer], 1);
                    WIDE_ANCHOR(WIDE_CENTER);
                }
                gChoiceFrames = 0;
            }
        }
    }
    if (gDlgLineDone == 2) {
        Dragon_DrawSummary(gBiobankCursor + 1, 0, 0xB8);
        WIDE_ANCHOR(WIDE_LEFT);
        Dragon_DrawStatusPanel(gBiobankCursor + 1, -4, 0x10);
        WIDE_ANCHOR(WIDE_RIGHT);
        Dragon_DrawGearPanel(gBiobankCursor + 1, 0xA4, 0x10);
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
        if (gDlgText != gDlgEmptyLine) {
            if (gBiobankAction == 4) {
                if (gDlgText != gBiobankRemakeText) {
                    if (gRemakePhase == 0 || gRemakePhase == 3) {
                        Dlg_DrawNextIcon();
                    }
                }
            }
        }
#ifndef VERSION_JP
        if (gDlgTextHasMore != 0) {
            if (gDlgLineDone != 2) {
                Dlg_DrawNextIcon();
            }
        }
#endif
    }
    if (gBiobankAction == 0) {
        if (gPadPressed & SM_PAD_OK) {
#ifndef VERSION_JP
            if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
                gBiobankHelpPage++;
            } else {
#endif
                if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 2) {
                    if (gSave[0].unk320[0].kind == 0) {
                        if (gSave[0].unk320[gBiobankCursor + 1].kind == 0) {
                            if (gBiobankLastCell == gBiobankCursor + 1) {
                                Snd_PlaySe(1);
                                gDlgText = gBiobankRemakeText;
                                gBiobankAction = 4;
                            } else {
                                Snd_PlaySe(4);
                                gDlgText = gBiobankNoMemoryText;
                            }
                        } else {
                            Snd_PlaySe(1);
                            gDlgText = gBiobankReviveText;
                            gBiobankAction = 1;
                        }
                    } else {
                        switch (gSave[0].unk320[0].awake) {
                        case 0:
                            Snd_PlaySe(4);
                            gDlgText = gBiobankCocoonText;
                            break;
                        case 1:
                            Snd_PlaySe(1);
                            if (gSave[0].unk320[gBiobankCursor + 1].kind == 0) {
                                gDlgText = gBiobankStoreText;
                                gBiobankAction = 2;
                            } else {
                                gDlgText = gBiobankSwapText;
                                gBiobankAction = 3;
                            }
                            break;
                        }
                    }
                    gDlgLineDone = 0;
                    gChoiceCursor = 0;
                }
#ifndef VERSION_JP
            }
#endif
        } else if (gPadPressed & SM_PAD_BACK) {
#ifndef VERSION_JP
            if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
                gBiobankHelpPage++;
            } else
#endif
            if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 2) {
                Snd_PlaySe(4);
                gBiobankCursor = 0;
                gBiobankStep = 0x80000001;
            } else if (gDlgLineDone == 2) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        } else {
            if (gPadPressed & BC_PAD_STATUS) {
                if (gSave[0].unk320[gBiobankCursor + 1].kind != 0) {
                    if (gDlgLineDone == 2) {
                        gDlgText = gDlgEmptyLine;
                        gDlgLineDone = 0;
                        return;
                    }
                    Snd_PlaySe(1);
                    Dragon_CalcDamageEvasion(0, gBiobankCursor + 1);
                    gDlgLineDone = 2;
                    return;
                }
                Snd_PlaySe(4);
                return;
            }
#ifndef VERSION_JP
            if (gPadPressed & 0x80) {
                if (gDlgTextHasMore != 0) {
                    gBiobankHelpPage++;
                }
            } else
#endif
            if (gPadRepeat & 0x1000) {
                if (gDlgLineDone != 2) {
                    u32 v;
                    Snd_PlaySe(0);
                    v = gBiobankCursor;
                    if (v == 0 || v == 8) {
                        gBiobankCursor = v + 7;
                    } else {
                        gBiobankCursor = v - 1;
                    }
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if (gPadRepeat & 0x4000) {
                if (gDlgLineDone != 2) {
                    u32 v;
                    Snd_PlaySe(0);
                    v = gBiobankCursor;
                    if (v == 7 || v == 0xF) {
                        gBiobankCursor = v - 7;
                    } else {
                        gBiobankCursor = v + 1;
                    }
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if ((gPadRepeat & 0xA000) && gDlgLineDone != 2) {
                Snd_PlaySe(0);
                if (gBiobankCursor >= 8) {
                    gBiobankCursor = gBiobankCursor - 8;
                } else {
                    gBiobankCursor = gBiobankCursor + 8;
                }
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        }
    } else if (gBiobankAction != 4) {
        if (gDlgTextDone != 0) {
            s32 ok = Menu_DrawChoices(gChoiceCursor, 0, 2) & 0xFF;
            if (gPadPressed & SM_PAD_OK) {
                if (ok != 0) {
                    if (gChoiceCursor == 0) {
                        switch (gBiobankAction) {
                        case 1:
#ifndef VERSION_JP
                            if (gSave[0].unk320[gBiobankCursor + 1].kind == gBiobankAction) {
                                gBiobankLastCell = gBiobankCursor + 1;
                            } else {
                                gBiobankLastCell = 0;
                            }
#endif
                            gSave[0].unk320[0] = gSave[0].unk320[gBiobankCursor + 1];
                            gSave[0].unk320[gBiobankCursor + 1].kind = 0;
                            gSave[0].unk320[gBiobankCursor + 1].gear[0].unk0 = 0x64;
                            gSave[0].unk320[gBiobankCursor + 1].gear[1].unk0 = 0x4E;
#ifdef VERSION_JP
                            gBiobankLastCell = gBiobankCursor + 1;
                            /* As US: only a dragon with the marker 1 can come back with the remake. */
                            RULE_DO(RULE_CAUGHT_DRAGON, if (gSave[0].unk320[0].kind != 1) { gBiobankLastCell = 0; });
#endif
                            break;
                        case 2:
                            gSave[0].unk320[gBiobankCursor + 1] = gSave[0].unk320[0];
                            Mem_Clear(&gSave[0].unk320[0].kind, sizeof(DragonRec));
                            gSave[0].unk320[0].gear[0].unk0 = 0x64;
                            gSave[0].unk320[0].gear[1].unk0 = 0x4E;
                            gBiobankLastCell = 0;
                            break;
                        case 3:
                            *(DragonRec *)buf = gSave[0].unk320[0];
                            gSave[0].unk320[0] = gSave[0].unk320[gBiobankCursor + 1];
                            gSave[0].unk320[gBiobankCursor + 1] = *(DragonRec *)buf;
                            gBiobankLastCell = 0;
                            break;
                        }
                    }
                    Snd_PlaySe(1);
                    gBiobankAction = 0;
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                if (ok != 0) {
                    Snd_PlaySe(4);
                    gDlgText = gDlgEmptyLine;
                    gBiobankAction = 0;
                    gDlgLineDone = 0;
                }
            } else if ((gPadRepeat & 0x5000) && ok != 0) {
                Snd_PlaySe(0);
                if (gChoiceCursor == 0) {
                    gChoiceCursor = 1;
                } else {
                    gChoiceCursor = 0;
                }
            }
        }
    } else if (gDlgTextDone != 0) {
        if (gRemakePhase == 1) {
            Biobank_DrawRemake();
            gRemakeFrames++;
            if (gRemakeFrames >= 0x41) {
                gRemakePhase = 2;
                gRemakeResult = Rng_Range(2);
                switch (gRemakeResult) {
                case 0:
                    Fade_Start(0x10001, 0x20, 0x50000000, 0);
                    gSave[0].unk320[gBiobankLastCell].kind = 1;
                    break;
                case 1:
                    Fade_Start(0x10001, 0x20, 0x60000000, 0);
                    break;
                }
            }
        } else if (gRemakePhase == 2) {
            s16 v;
            switch (gRemakeResult) {
            case 0:
                Fade_Start(0x10000, 0x20, 0x50000000, 0);
                break;
            case 1:
                Fade_Start(0x10000, 0x20, 0x60000000, 0);
                break;
            }
            v = Shop_SlideDistance(0, 0x10);
            gSprites[9].x = v;
            gSprites[8].x = v;
            gSprites[7].x = v;
            gSprites[6].b = 0x80;
            gSprites[6].g = 0x80;
            gSprites[6].r = 0x80;
            gDlgLineDone = 0;
            k = gRemakeResult;
            gRemakePhase = 3;
            gRemakeResult = 0;
            gDlgText = gRemakeResultTexts[k];
        }
#ifdef VERSION_JP
        if (gPadPressed & SM_PAD_OK) {
            if (gRemakePhase == 0) {
                gRemakePhase = 1;
                gRemakeReady = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            } else if (gDlgTextDone != 0 && gRemakePhase == 3 && gSprites[6].r == 0x80) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBiobankAction = 0;
                gRemakePhase = 0;
                gBiobankLastCell = 0;
            }
        } else if ((gPadPressed & SM_PAD_BACK) && gDlgTextDone != 0) {
            if (gRemakePhase == 0) {
                Snd_PlaySe(1);
                gBiobankCursor = 0;
                gBiobankStep = 0x80000001;
            } else if (gRemakePhase == 3 && gSprites[6].r == 0x80) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBiobankAction = 0;
                gRemakePhase = 0;
                gBiobankLastCell = 0;
            }
        }
#else
        if (gPadPressed & SM_PAD_OK) {
            if (gRemakePhase == 0) {
                gRemakePhase = 1;
                gRemakeReady = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            if (gDlgTextDone != 0) {
                if (gRemakePhase == 0) {
                    Snd_PlaySe(1);
                    gBiobankCursor = 0;
                    gBiobankStep = 0x80000001;
                }
            }
        } else if ((gPadPressed & 0x80) && gDlgTextDone != 0 && gRemakePhase == 3 &&
                   gSprites[6].r == 0x80) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gBiobankAction = 0;
            gRemakePhase = 0;
            gBiobankLastCell = 0;
        }
#endif
    }
    return;
idle:
    if (gBiobankAction == 4 && gDlgTextDone != 0 && gRemakePhase == 2) {
        Biobank_DrawRemake();
    }
}

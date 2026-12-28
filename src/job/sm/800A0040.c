#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_Unload(s32 arg0);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void Snd_LoadBgm(s32 arg0);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void File_Load(char *name, void *dst);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void printf(char *fmt, ...);
void Model_UnpackGear(s32 arg0, s32 arg1, s32 arg2);
void Model_InitCoords(void);
void Model_LinkObjects(s32 arg0, s32 arg1, s32 arg2);
void Model_SetAnim(s32 arg0, s32 arg1);
void Snd_PlayBgm(s32 arg0);
void Gfx_SetClipAreas(void *arg0, s16 x0, s16 y0, s16 x1, s16 y1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Model_Draw(s32 arg0, s32 arg1);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void Dragon_DrawStatusPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawGearPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawSummary(s32 arg0, s32 arg1, s32 arg2);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void TownMap_Enter(s32 place);

/* The button that shows the next panel: US 0x20, JP 0x10. */
#ifdef VERSION_JP
#define TM_PAD_PANEL 0x10
#else
#define TM_PAD_PANEL 0x20
#endif

/* The VRAM y and the texture v of the place markers. */
#ifdef VERSION_JP
#define TM_MARK_Y 0x1A8
#define TM_MARK_V 0xA8
#else
#define TM_MARK_Y 0x170
#define TM_MARK_V 0x70
#endif

#define setaddr(p, _addr) (((PTag *)(p))->addr = (_addr))
#define getaddr(p) (((PTag *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, PS1_LINK(p))

/* US 0x800A0040 */
void TownMap_Run(void) {
    s32 buf[8];
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    GsCOORDINATE2 *rec;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Snd_Unload(7);
        Snd_LoadSeBank(1, 2);
        Snd_LoadBgm(2);
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
        D_8010D228 = 0;
        Box_Set(0, 0x60000000, -0xA0, 0x44, 0x140, 0x34, 0x96, 0x32, 0);
#ifdef VERSION_JP
        Box_Set(1, 0x60000000, -0xC, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
#else
        Box_Set(1, 0x60000000, -0x34, -0x6C, 0xC0, 0x18, 0x96, 0x32, 0);
#endif
        Box_Set(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        Box_Set(3, 0x60000000, -0xC, -0x54, 0x98, 0x98, 0x96, 0x32, 0);
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0x10, 0x30, 0x20, 0x20, 0, 0, 0x2C0, 0x120);
        Sprite_Set(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        D_8010D230[8] = gSceneState[0];
        File_Load(gTownMapPicturesFile, PS1_ADDR(0x80160000));
        Tim_LoadBackground(0);
        if (gSave[0].unk320[0].kind != 0) {
            for (i = 0; i < 9; i++) {
                Tim_LoadEntryAt(i + 2, gTownPlacePos[i][0] + gTownPlacePos[i][1],
                              gTownPlacePos[i][2] + 0x100, i * 16 + 0x2C0, 0x1F2);
            }
            if (gSave[0].unk320[0].kind != 0) {
                if (gSave[0].unk320[0].awake != 0) {
                    Gfx_InitView();
                    i = gSave[0].unk320[0].species;
                    Model_LoadDragon(0, i, gModelForms[gSave[0].unk320[0].stage[1]][gSave[0].unk320[0].stage[0]]);
                    Model_LoadGearFiles();
                    i = gSave[0].unk320[0].gear[0].unk0;
                    if (gSave[0].unk320[0].gear[0].unk0 >= 100) {
                        i = 0;
                    }
                    j = gSave[0].unk320[0].gear[1].unk0;
                    if (gSave[0].unk320[0].gear[1].unk0 >= 78) {
                        j = 0;
                    }
                    printf(gTownMapGearDebugFormat, i, j);
                    Model_UnpackGear(0, i, j);
                    Model_InitCoords();
                    i = 0;
                    j = 0;
                    if (gSave[0].unk320[0].gear[0].unk0 >= 100) {
                        i = 1;
                    }
                    if (gSave[0].unk320[0].gear[1].unk0 >= 78) {
                        j = 1;
                    }
                    Model_LinkObjects(0, i, j);
                    Model_SetAnim(0, 0);
                } else {
                    Tim_LoadEntryAt(1, 0x240, 0x180, 0x3B0, 0x1EE);
                }
            }
        }
        gModelRots[0].vx = -0x20;
        gModelRots[0].vy = 0x850;
        gModelRots[0].vz = 0x800;
        rec = &gModelCoords[0];
        rec->coord.t[0] = -0x4B0;
        rec->coord.t[1] = 0x240;
        rec->coord.t[2] = 0x2800;
        if (gSave[0].unk320[0].species == 8 || gSave[0].unk320[0].species == 18) {
            j = gModelForms[gSave[0].unk320[0].stage[1]][gSave[0].unk320[0].stage[0]];
            switch (j) {
            case 1:
            case 2:
            case 9:
            case 10:
                rec->coord.t[1] = 0x340;
                break;
            }
        }
        Snd_PlayBgm(0);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x10, 0x30, 0x50, 0x70, 0, 0, 0x2C0, 0x1F2);
        Gfx_SetClipAreas(D_8010D0C0, 8 - WIDE_COLUMNS, 0x38, 0x60 - WIDE_COLUMNS, 0xA8);
        Gfx_SetClipAreas(D_8010D0E0, 0, 0, 0x140, 0xF0);
        Dragon_ApplyGrowth(0, 0, 0, 0, 0, 0, 0);
        if (gSave[0].unk228[3] == 6) {
            if (gSave[0].unk228[0] == 201 && gSave[0].unk228[1] == 1 && gSave[0].unk228[2] == 1 &&
                gSession[0].unk40 != 0) {
                gSceneState[0] = 7;
            } else {
                gSceneState[0] = 0;
            }
        }
        gTownMapStep = 0;
        gSmScene.s.unk2 = 0;
        D_8010D288[0] = 0;
        D_8010D288[1] = 1;
        D_8010D150 = 0;
    }
    if (gPadHeld & 2) {
        gModelRots[0].vy += 0x10;
    }
    if (gPadHeld & 1) {
        gModelRots[0].vy -= 0x10;
    }
    switch (gTownMapStep) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        gTownMapStep++;
    case 1:
        if (gFade.unk6 == 0) {
            gTownMapStep++;
        }
        break;
    case 2:
        switch (D_8010D228) {
        case 0:
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                gTownMapStep++;
            } else if (gPadPressed & TM_PAD_PANEL) {
                if (gSave[0].unk320[0].kind != 0) {
                    D_8010D228 = 1;
                }
            } else if ((gPadRepeat & gTownNextMasks[gSceneState[0]][0]) ||
                       (gPadRepeat & gTownNextMasks[gSceneState[0]][1])) {
                Snd_PlaySe(0);
                gSceneState[0]++;
            } else if ((gPadRepeat & gTownPrevMasks[gSceneState[0]][0]) ||
                       (gPadRepeat & gTownPrevMasks[gSceneState[0]][1])) {
                Snd_PlaySe(0);
                gSceneState[0]--;
            }
            break;
        case 1:
            WIDE_ANCHOR(WIDE_RIGHT);
            /* The place of the box of the panel. */
            WIDE_DO(Wide_SortPanelSides(-0xC, -0x54, 0x98, 0x98, &gOt0[gActiveBuffer], 4););
            Dragon_DrawStatusPanel(0, 0x90, 0x20);
            WIDE_ANCHOR(WIDE_CENTER);
#ifdef VERSION_JP
            /* JP has one button for the next panel, and no back test. */
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 2;
            }
#else
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 2;
            } else if (gPadPressed & SM_PAD_BACK) {
                D_8010D228 = 0;
            }
#endif
            break;
        case 2:
            WIDE_ANCHOR(WIDE_RIGHT);
            /* The place of the box of the panel. */
            WIDE_DO(Wide_SortPanelSides(-0xC, -0x54, 0x98, 0x98, &gOt0[gActiveBuffer], 4););
            Dragon_DrawGearPanel(0, 0x90, 0x20);
            WIDE_ANCHOR(WIDE_CENTER);
#ifdef VERSION_JP
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 0;
            }
#else
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 0;
            } else if (gPadPressed & SM_PAD_BACK) {
                D_8010D228 = 0;
            }
#endif
            break;
        default:
            D_8010D228 = 0;
            break;
        }
        gSceneState[0] &= 7;
        break;
    case 3:
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gTownMapStep++;
    case 4:
        if (gFade.unk6 == 0) {
            gTownMapStep++;
        }
        break;
    default:
        TownMap_Enter(gSceneState[0]);
        break;
    }
    WIDE_ANCHOR(WIDE_LEFT);
#ifdef VERSION_JP
    /* JP draws one help panel, and only on the map. */
    if (gSave[0].unk320[0].kind != 0) {
        if (D_8010D228 == 0) {
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
        }
    }
#else
    if (gSave[0].unk320[0].kind != 0) {
        switch (D_8010D228) {
        case 0:
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x5C, 0xAC, 0x38, 0x10, 0xB8, 0xA0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x94, 0xAC, 0x38, 0x10, 0xB8, 0xB0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
            break;
        case 1:
        case 2:
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0x9C, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0xC, 0xAC, 0x38, 0x10, 0xB8, 0xC0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 4);
            break;
        }
    } else {
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0xC0, 0x38, 0x20, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
    }
#endif
    if (gTownMapStep < 5) {
        if (gSave[0].unk320[0].kind != 0 && (gSave[0].unk320[0].awake == 0 || D_8010D228 == 0)) {
            Sprite_Set(7, 0, gTownPlacePos[8][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          gTownPlacePos[8][1] * 4, gTownPlacePos[8][2], 0x340, 0x1F2);
            GsSortSprite(&gSprites[7], &gOt0[gActiveBuffer], 4);
            Sprite_Set(7, 0, gTownPlacePos[gSceneState[0]][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          gTownPlacePos[gSceneState[0]][1] * 4, gTownPlacePos[gSceneState[0]][2],
                          gSceneState[0] * 16 + 0x2C0, 0x1F2);
            GsSortSprite(&gSprites[7], &gOt2[gActiveBuffer], 0);
        }
        if (gSave[0].unk320[0].kind != 0) {
            if (gSave[0].unk320[0].awake != 0) {
                if (D_8010D228 == 0) {
                    addPrim(gOt1[gActiveBuffer].org + 1, &D_8010D0E0[gActiveBuffer]);
                    addPrim(gOt2[gActiveBuffer].org, &D_8010D0C0[gActiveBuffer]);
                }
                Model_Draw(0, 0);
            } else {
                Sprite_Set(7, 0, 0x240, 0x180, 0, 8, 0x38, 0x58, 0x70, 0, 0x80, 0x3B0, 0x1EE);
                GsSortSprite(&gSprites[7], &gOt0[gActiveBuffer], 5);
            }
        }
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(gDateUnits[i], i * 32 + 0xB8, 0x10, 3);
    }
    i = gSave[0].unk228[0];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 4; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 - 8;
        gSprites[0].u = gDigitRects[buf[i + 4]][0];
        gSprites[0].v = gDigitRects[buf[i + 4]][2];
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
    }
    i = gSave[0].unk228[1];
    Text_DrawNumber(i, 0xC8, 0x10, 2);
    i = gSave[0].unk228[2];
    Text_DrawNumber(i, 0xE8, 0x10, 2);
    i = gSave[0].unk228[3];
    Text_DrawNumber(i, 0x108, 0x10, 2);
#else
    i = gSave[0].unk228[0];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 4; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 + 0x38;
        gSprites[0].u = gDigitRects[buf[i + 4]][0];
        gSprites[0].v = gDigitRects[buf[i + 4]][2];
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
    }
    i = gSave[0].unk228[1] - 1;
    for (j = 0; j < 9; j++) {
        Text_DrawGlyph(gMonthNames[i][j], 0x70 + j * 8, 0x11, 3);
    }
    i = gSave[0].unk228[2];
    Text_DrawNumber(i, 0xB8, 0x10, 2);
    i = gSave[0].unk228[3];
    Text_DrawNumber(i, 0x100, 0x10, 2);
    for (i = 0; i < 2; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 + 0x78;
        gSprites[0].u = gDigitRects[0][0];
        gSprites[0].v = gDigitRects[0][2];
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
    }
    Text_DrawGlyph(0x5AF, 0xC8, 0xF, 3);
    Text_DrawGlyph(0x5AD, 0x110, 0xF, 3);
#endif
    WIDE_DO(Wide_SortPanelSides(gBoxes[1].x, gBoxes[1].y, gBoxes[1].w, gBoxes[1].h, &gOt0[gActiveBuffer], 4););
    GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
    WIDE_ANCHOR(WIDE_CENTER);
    WIDE_DO(if (gSave[0].unk320[0].kind != 0) {
        Wide_SortPanelSides(-0xA0 - WIDE_COLUMNS, 0x44, 0x140 + WIDE_COLUMNS * 2, 0x34, &gOt0[gActiveBuffer], 4);
    });
    Dragon_DrawSummary(0, 0, 0xB8);
    D_8010D190[1] = 0;
    D_8010D190[0] = 0;
    Sprite_Set(1, 0, 0x2C0, 0x100, 0,
                  gTownLabelSprites[gSceneState[0]][0] + D_8010D190[0],
                  gTownLabelSprites[gSceneState[0]][1] + D_8010D190[1],
                  gTownLabelSprites[gSceneState[0]][2], gTownLabelSprites[gSceneState[0]][3],
                  gTownLabelSprites[gSceneState[0]][4], gTownLabelSprites[gSceneState[0]][5],
                  0x380, 0x1E8);
    GsSortSprite(&gSprites[1], &gOt3[gActiveBuffer], 0);
    for (i = 0; i < 8; i++) {
        x = gTownMarkPos[i][0];
        y = gTownMarkPos[i][1];
        if (i == gSceneState[0]) {
            Sprite_Set(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EE);
        } else {
            Sprite_Set(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EF);
        }
        GsSortSprite(&gSprites[2], &gOt3[gActiveBuffer], 0);
    }
    /* The light of the hour is over all of the picture. The sides stay black. */
    WIDE_DO(Wide_CoverSides(&gOt3[gActiveBuffer], 0););
    j = gSave[0].unk228[3] / 3 - 2;
    if (j != 2 && j != 3) {
        i = 2;
        gBoxes[i].attribute = gTownLightColors[j][0];
        gBoxes[i].r = gTownLightColors[j][1];
        gBoxes[i].g = gTownLightColors[j][2];
        gBoxes[i].b = gTownLightColors[j][3];
        GsSortBoxFill(&gBoxes[i], &gOt3[gActiveBuffer], 1);
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
    }
}

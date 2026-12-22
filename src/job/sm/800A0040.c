#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_Unload(s32 arg0);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void Snd_LoadBgm(s32 arg0);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void File_Load(char *name, s32 dst);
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

/* The tag word of a PsyQ primitive (libgpu.h P_TAG). */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

/* A 12-byte draw primitive. */
typedef struct {
    /* 0x0 */ PTag tag;
    /* 0x4 */ u32 code[2];
} Prim0C;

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

#define setaddr(p, _addr) (((PTag *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((PTag *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

extern s32 gTownMapStep;
extern s32 D_8010D228;
extern s32 D_8010D230[];
extern s32 gSceneState[];
extern s32 D_8010D250;
extern s32 D_8010D288[];
extern s32 D_8010D150;
extern s32 D_8010D190[];
extern Prim0C D_8010D0C0[];
extern Prim0C D_8010D0E0[];
extern char D_8009D8A4[];
extern char D_8009D8B0[];
extern s32 D_800E4C6C[][3];
extern u8 D_800E4694[][6];
extern s32 D_800E4BEC[][2];
extern s32 D_800E4C2C[][2];
extern s16 D_800E4BCC[][2];
extern s16 D_800E4B6C[][6];
extern s32 D_800E4AE4[][4];
extern u8 gDigitRects[][4];
extern s16 gMonthNames[][9];
#ifdef VERSION_JP
/* JP-only: the four glyphs of the date label. */
extern s16 D_800E0318_jp[];
#endif

/* US 0x800A0040 */
void TownMap_Run(void) {
    s32 buf[8];
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    GsCOORDINATE2 *rec;

    if (D_8008A778.s.unk2 != 0) {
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
        D_8010D250 = gSceneState[0];
        File_Load(D_8009D8A4, 0x80160000);
        Tim_LoadBackground(0);
        if (gSave[0].unk320[0].unk0 != 0) {
            for (i = 0; i < 9; i++) {
                Tim_LoadEntryAt(i + 2, D_800E4C6C[i][0] + D_800E4C6C[i][1],
                              D_800E4C6C[i][2] + 0x100, i * 16 + 0x2C0, 0x1F2);
            }
            if (gSave[0].unk320[0].unk0 != 0) {
                if (gSave[0].unk320[0].unk3 != 0) {
                    Gfx_InitView();
                    i = gSave[0].unk320[0].unk1;
                    Model_LoadDragon(0, i, D_800E4694[gSave[0].unk320[0].unk28[1]][gSave[0].unk320[0].unk28[0]]);
                    Model_LoadGearFiles();
                    i = gSave[0].unk320[0].unk6F[0].unk0;
                    if (gSave[0].unk320[0].unk6F[0].unk0 >= 100) {
                        i = 0;
                    }
                    j = gSave[0].unk320[0].unk6F[1].unk0;
                    if (gSave[0].unk320[0].unk6F[1].unk0 >= 78) {
                        j = 0;
                    }
                    printf(D_8009D8B0, i, j);
                    Model_UnpackGear(0, i, j);
                    Model_InitCoords();
                    i = 0;
                    j = 0;
                    if (gSave[0].unk320[0].unk6F[0].unk0 >= 100) {
                        i = 1;
                    }
                    if (gSave[0].unk320[0].unk6F[1].unk0 >= 78) {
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
        if (gSave[0].unk320[0].unk1 == 8 || gSave[0].unk320[0].unk1 == 18) {
            j = D_800E4694[gSave[0].unk320[0].unk28[1]][gSave[0].unk320[0].unk28[0]];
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
        Gfx_SetClipAreas(D_8010D0C0, 8, 0x38, 0x60, 0xA8);
        Gfx_SetClipAreas(D_8010D0E0, 0, 0, 0x140, 0xF0);
        Dragon_ApplyGrowth(0, 0, 0, 0, 0, 0, 0);
        if (gSave[0].unk228[3] == 6) {
            if (gSave[0].unk228[0] == 201 && gSave[0].unk228[1] == 1 && gSave[0].unk228[2] == 1 &&
                D_80086360[0].unk40 != 0) {
                gSceneState[0] = 7;
            } else {
                gSceneState[0] = 0;
            }
        }
        gTownMapStep = 0;
        D_8008A778.s.unk2 = 0;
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
                if (gSave[0].unk320[0].unk0 != 0) {
                    D_8010D228 = 1;
                }
            } else if ((gPadRepeat & D_800E4BEC[gSceneState[0]][0]) ||
                       (gPadRepeat & D_800E4BEC[gSceneState[0]][1])) {
                Snd_PlaySe(0);
                gSceneState[0]++;
            } else if ((gPadRepeat & D_800E4C2C[gSceneState[0]][0]) ||
                       (gPadRepeat & D_800E4C2C[gSceneState[0]][1])) {
                Snd_PlaySe(0);
                gSceneState[0]--;
            }
            break;
        case 1:
            Dragon_DrawStatusPanel(0, 0x90, 0x20);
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
            Dragon_DrawGearPanel(0, 0x90, 0x20);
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
#ifdef VERSION_JP
    /* JP draws one help panel, and only on the map. */
    if (gSave[0].unk320[0].unk0 != 0) {
        if (D_8010D228 == 0) {
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
        }
    }
#else
    if (gSave[0].unk320[0].unk0 != 0) {
        switch (D_8010D228) {
        case 0:
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x5C, 0xAC, 0x38, 0x10, 0xB8, 0xA0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x94, 0xAC, 0x38, 0x10, 0xB8, 0xB0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
            break;
        case 1:
        case 2:
            Sprite_Set(1, 0, 0x2C0, 0x100, 0, 0xC, 0x9C, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0xC, 0xAC, 0x38, 0x10, 0xB8, 0xC0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 4);
            break;
        }
    } else {
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0xC0, 0x38, 0x20, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[D_800972FC], 2);
    }
#endif
    if (gTownMapStep < 5) {
        if (gSave[0].unk320[0].unk0 != 0 && (gSave[0].unk320[0].unk3 == 0 || D_8010D228 == 0)) {
            Sprite_Set(7, 0, D_800E4C6C[8][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          D_800E4C6C[8][1] * 4, D_800E4C6C[8][2], 0x340, 0x1F2);
            GsSortSprite(&gSprites[7], &gOt0[D_800972FC], 4);
            Sprite_Set(7, 0, D_800E4C6C[gSceneState[0]][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          D_800E4C6C[gSceneState[0]][1] * 4, D_800E4C6C[gSceneState[0]][2],
                          gSceneState[0] * 16 + 0x2C0, 0x1F2);
            GsSortSprite(&gSprites[7], &gOt2[D_800972FC], 0);
        }
        if (gSave[0].unk320[0].unk0 != 0) {
            if (gSave[0].unk320[0].unk3 != 0) {
                if (D_8010D228 == 0) {
                    addPrim(gOt1[D_800972FC].org + 1, &D_8010D0E0[D_800972FC]);
                    addPrim(gOt2[D_800972FC].org, &D_8010D0C0[D_800972FC]);
                }
                Model_Draw(0, 0);
            } else {
                Sprite_Set(7, 0, 0x240, 0x180, 0, 8, 0x38, 0x58, 0x70, 0, 0x80, 0x3B0, 0x1EE);
                GsSortSprite(&gSprites[7], &gOt0[D_800972FC], 5);
            }
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(D_800E0318_jp[i], i * 32 + 0xB8, 0x10, 3);
    }
    i = gSave[0].unk228[0];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 4; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 - 8;
        gSprites[0].u = gDigitRects[buf[i + 4]][0];
        gSprites[0].v = gDigitRects[buf[i + 4]][2];
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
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
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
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
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    Text_DrawGlyph(0x5AF, 0xC8, 0xF, 3);
    Text_DrawGlyph(0x5AD, 0x110, 0xF, 3);
#endif
    GsSortBoxFill(&gBoxes[1], &gOt0[D_800972FC], 4);
    Dragon_DrawSummary(0, 0, 0xB8);
    D_8010D190[1] = 0;
    D_8010D190[0] = 0;
    Sprite_Set(1, 0, 0x2C0, 0x100, 0,
                  D_800E4B6C[gSceneState[0]][0] + D_8010D190[0],
                  D_800E4B6C[gSceneState[0]][1] + D_8010D190[1],
                  D_800E4B6C[gSceneState[0]][2], D_800E4B6C[gSceneState[0]][3],
                  D_800E4B6C[gSceneState[0]][4], D_800E4B6C[gSceneState[0]][5],
                  0x380, 0x1E8);
    GsSortSprite(&gSprites[1], &gOt3[D_800972FC], 0);
    for (i = 0; i < 8; i++) {
        x = D_800E4BCC[i][0];
        y = D_800E4BCC[i][1];
        if (i == gSceneState[0]) {
            Sprite_Set(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EE);
        } else {
            Sprite_Set(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EF);
        }
        GsSortSprite(&gSprites[2], &gOt3[D_800972FC], 0);
    }
    j = gSave[0].unk228[3] / 3 - 2;
    if (j != 2 && j != 3) {
        i = 2;
        gBoxes[i].attribute = D_800E4AE4[j][0];
        gBoxes[i].r = D_800E4AE4[j][1];
        gBoxes[i].g = D_800E4AE4[j][2];
        gBoxes[i].b = D_800E4AE4[j][3];
        GsSortBoxFill(&gBoxes[i], &gOt3[D_800972FC], 1);
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[D_800972FC], 1);
    }
}

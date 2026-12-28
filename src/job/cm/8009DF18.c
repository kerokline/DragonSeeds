#include "cm.h"
#include "rules.h"
#include "smooth.h"

/* The panel waits for a card. With random dragons, it needs no card. */
#define WAITS_FOR_CARD(p) RULE(RULE_RANDOM_DRAGONS, 0, gCardPoll.unkC[p][3] == 4)

/* JP (JP disc) draws other text: glyphs 16 pixels wide, or 12 pixels wide in
   the menu rows, with other lengths and places. The pad masks are the ones of
   800A2F60.c in JOB/TM.X. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define GLYPH_W 16
#define DIGIT_GLYPH 0x22
#define WAIT_X 0x28
#define WAIT_MARK_X 0x68
#define HEAD_LEN 7
#define HEAD_X 0x10
#define NAME_LEN 6
#define NAME_X 8
#define BAR_W 0x80
#define BAR_X 0xA0
#define MENU_LEN 8
#define MENU_GLYPH_X(x, i) ((x) + (s16)((i) * 12 + 0x10))
#define LABEL_LEN 4
#define LABEL_GLYPH_X(x, i) ((x) + (s16)((i) * 16 + 8))
#define COLON_X 0x60
#define STAT_X 0x58
#define KIND_LEN 8
#define COLOR_LEN 2
#define END_LEN 6
#define END_X 0x20
#else
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define GLYPH_W 8
#define DIGIT_GLYPH 0x5B7
#define WAIT_X 0x38
#define WAIT_MARK_X 0x60
#define HEAD_LEN 15
#define HEAD_X 8
#define NAME_LEN 10
#define NAME_X 0x18
#define BAR_W 0x60
#define BAR_X 0x90
#define MENU_LEN 16
#define MENU_GLYPH_X(x, i) ((x) + (i) * 8)
#define LABEL_LEN 8
#define LABEL_GLYPH_X(x, i) ((x) + (i) * 8)
#define COLON_X 0x68
#define STAT_X 0x60
#define KIND_LEN 12
#define COLOR_LEN 7
#define END_LEN 16
#define END_X 0x10
#endif
/* REFACTOR(view): gTeamWaitPictures[p][k]. Only a flat index into row 0 gives the
 * address code of the US exe. JP matches with both forms. */
#define WAIT_UV(p, k) gTeamWaitPictures[0][(p) * 4 + (k)]

void Team_MakeFromCard(s32 arg0, s32 arg1);
s32 Team_CalcStat(s32 arg0, s32 arg1);
#ifdef VERSION_JP
void printf(char *, ...);
#endif
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void GsSortBoxFill(GsBOXF *, GsOT *, s32);
void GsSortSprite(GsSPRITE *, GsOT *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                        s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009DF18 (JOB/CM.X) */
s32 Team_RunSetupPanel(s32 p, s32 noInput) {
    s32 ret;
    s32 y;
    s32 flags;
    s32 pad;
    s32 i;
    s32 j;
    s32 x;
    s32 n;
    s32 id;
    s32 type;

    if (noInput != 0) {
        pad = 0;
    } else if (p == 0) {
        pad = gPadPressed;
    } else {
        pad = gPad2Pressed;
    }
    ret = 0;
    flags = 0;

    switch (gTeamPanels[p].unk0) {
    case 0:
        gCardPort[p].unk20[3] = 0;
        gTeamPanels[p].unk0++;
    case 1:
        if (gCardPoll.unk4[p] == 1) {
            if (WAITS_FOR_CARD(p)) {
                gPanelQuitFlags[p] = 6;
            } else {
                gTeamPanels[p].unk0++;
                gPanelQuitFlags[p] = 2;
            }
        }
        flags |= 1;
        break;
    case 2:
        if (gCardPoll.unk4[p] == 0) {
            flags |= 1;
            break;
        }
        Team_MakeFromCard(p, gCardPoll.unkC[p][3]);
#ifdef VERSION_JP
        printf(gTeamSlotFormat, p);
#endif
        gTeamPanels[p].unk4 = 0;
        gTeamPanels[p].unk10 = 0;
        gTeamPanels[p].unk14 = 0;
        if (gCardPort[p].unk20[3] != 0) {
            gTeamPanels[p].unk0 = 0;
            flags |= 1;
            break;
        }
        if (gCardPort[p].unk20[2] != 0) {
            flags |= 1;
            break;
        }
        gTeamPanels[p].unk0++;
    case 3:
        switch (gTeamPanels[p].unk4) {
        case 0:
            gPanelQuitFlags[p] = 6;
            gTeamPanels[p].unk4++;
        case 1:
            if (pad & 0x5000) {
                Snd_PlaySe(0);
                gTeamPanels[p].unk10 = (gTeamPanels[p].unk10 + 1) & 1;
            } else if (pad & PAD_OK) {
                Snd_PlaySe(1);
                if (gTeamPanels[p].unk10 == 0) {
                    gTeamPanels[p].unk0++;
                } else {
                    gTeamPanels[p].unk4++;
                }
            }
            flags |= 0xA;
            break;
        case 2:
            gPanelQuitFlags[p] = 0;
            gTeamPanels[p].unk4++;
        case 3:
            if (pad & 0x1000) {
                Snd_PlaySe(0);
                if (gTeamPanels[p].unk14 <= 0) {
                    gTeamPanels[p].unk14 = 2;
                } else {
                    gTeamPanels[p].unk14--;
                }
            } else if (pad & 0x4000) {
                Snd_PlaySe(0);
                if (gTeamPanels[p].unk14 > 1) {
                    gTeamPanels[p].unk14 = 0;
                } else {
                    gTeamPanels[p].unk14++;
                }
            } else if (pad & PAD_OK) {
                Snd_PlaySe(1);
                gTeamPanels[p].unk4++;
            } else if (pad & PAD_BACK) {
                Snd_PlaySe(4);
                gTeamPanels[p].unk4 = 0;
            }
            flags |= 0x12;
            break;
        case 4:
            gTeamPanels[p].unk4++;
        case 5:
            if (pad & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gTeamPanels[p].unk4 = 2;
            }
            flags |= 4;
            break;
        }
        if (gCardPoll.unk4[p] == 1 && WAITS_FOR_CARD(p)) {
            gTeamPanels[p].unk0 = 0;
        }
        break;
    default:
        gPanelQuitFlags[p] = 0;
        gTeamPanels[p].unk0 = 100;
        if (pad & PAD_BACK) {
            Snd_PlaySe(4);
            gTeamPanels[p].unk0 = 2;
        }
        ret = 1;
        flags |= 0x22;
        break;
    }

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);

    if (flags & 1) {
        x = p * 0xA0 + WAIT_X;
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(gTeamSlotLabel[i], x + i * GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(p + DIGIT_GLYPH, p * 0xA0 + WAIT_MARK_X, 0x50, 3);
        Sprite_Set(1, 0, 0x280, 0, 0, WAIT_UV(p, 0), WAIT_UV(p, 1), 0x30, 0x40,
                      WAIT_UV(p, 2), WAIT_UV(p, 3), 0x3B0, 0x1E0);
        if (WAITS_FOR_CARD(p)) {
            j = (gFrameCount + p * 8) & 0xF;
            if (j & 8) {
                id = 0xF - j;
            } else {
                id = j;
            }
            gSprites[1].y += id;
        }
        SMOOTH_PLACE(2048, 0, 0);
        SMOOTH_SPRITE(&gSprites[1], p, 0);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 5);
    }

    x = p * 0xA0 + 0x10;
    y = 0x60;
    if (flags & 2) {
        if (!WAITS_FOR_CARD(p) || gTeamPanels[p].unk0 >= 100) {
            Text_DrawGlyph(p + DIGIT_GLYPH, x, 0x50, 3);
            j = 0x50;
            for (i = 0; i < HEAD_LEN; i++) {
                Text_DrawGlyph(gTeamHeadText[i], x + (s16)(i * GLYPH_W + HEAD_X), j, 3);
            }
            for (j = 0; j < 3; j++) {
                n = gTeamIds[p][j];
                for (i = 0; i < NAME_LEN; i++) {
                    Text_DrawGlyph(gRosterNames[n][i], x + (s16)(i * GLYPH_W + NAME_X),
                                   y + (s16)(j * 16 + 8), 3);
                }
            }
        }
    }

    if (flags & 0x10) {
        Box_Set(1, 0x50000000, -0xA0, -0x78, BAR_W, 0x10, 0x96, 0x32, 0);
        j = (gFrameCount << 3) & 0xFF;
        if (j & 0x80) {
            id = 0x11F - j;
        } else {
            id = j + 0x20;
        }
        gBoxes[1].x = x - BAR_X;
        gBoxes[1].y = y + (s16)(gTeamPanels[p].unk14 * 16 - 0x70);
        gBoxes[1].r = gBoxes[1].g = gBoxes[1].b = id;
        SMOOTH_PULSE(24 + p, gTeamPanels[p].unk14);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
        for (j = 0; j < 3; j++) {
            for (i = 0; i < MENU_LEN; i++) {
                Text_DrawGlyph(gTeamPickText[j][i], MENU_GLYPH_X(x, i), y + (s16)(j * 16 + 0x50), 3);
            }
        }
    }

    if (flags & 8) {
        for (i = 0; i < 2; i++) {
            s32 on;

            /* REFACTOR(weight): the colour set in these arms is dead (the test below selects it
             * again). It keeps the branch: with only `on` in the arms, jump.c makes xor/sltiu. */
            if (i == gTeamPanels[p].unk10) {
                on = 1;
                id = 0xA0;
            } else {
                on = 0;
                id = 0x30;
            }
            Menu_DrawFrame(on, gMenuButtons[i].x + p * 0xA0, gMenuButtons[i].y, gMenuButtons[i].tall);
            Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[i].x + p * 0xA0,
                          gMenuButtons[i].y, gMenuButtons[i].w, gMenuButtons[i].h, gMenuButtons[i].u,
                          gMenuButtons[i].v, 0x3B0, 0x1E0);
            if (i == gTeamPanels[p].unk10) {
                gSprites[6].r = gSprites[6].g = gSprites[6].b = 0xA0;
            } else {
                gSprites[6].r = gSprites[6].g = gSprites[6].b = 0x30;
            }
            GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
            Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[i].x + p * 0xA0, gMenuButtons[i].y,
                          gMenuButtons[i].w, gMenuButtons[i].h, gMenuButtons[i].u, gMenuButtons[i].v,
                          0x3B0, 0x1E0);
            gSprites[6].r = gSprites[6].g = gSprites[6].b = 0x40;
            GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        }
    }

    if (flags & 4) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        x = p * 0xA0 + 0x10;
        y = 0x50;
        for (j = 0; j < 7; j++) {
            for (i = 0; i < LABEL_LEN; i++) {
                Text_DrawGlyph(gTeamStatLabels[j][i], LABEL_GLYPH_X(x, i), y + (s16)(j * 16 + 0x20), 3);
            }
        }
        for (j = 0; j < 3; j++) {
            Text_DrawGlyph(gTeamStatUnits[j], x + COLON_X, y + (s16)(j * 16 + 0x60), 3);
        }
        j = gTeamPanels[p].unk14;
        n = gTeamIds[p][j];
        for (i = 0; i < NAME_LEN; i++) {
            Text_DrawGlyph(gRosterNames[n][i], x + (s16)(i * GLYPH_W + NAME_X), y, 3);
        }
        id = gRosterForms[n].species;
        if (id >= 10) {
            id -= 10;
        }
        id = id * 3;
#ifdef VERSION_JP
        for (i = 0; i < 5; i++) {
            Text_DrawGlyph(gSpeciesNames[id][i], x + i * 16, y + 0x10, 3);
        }
        Text_DrawGlyph(0x5A7, x + 0x50, y + 0x10, 3);
        id = gRosterForms[n].type;
        Text_DrawGlyph(gTypeNames[id][0], x + 0x58, y + 0x10, 3);
        Text_DrawGlyph(0x4AB, x + 0x68, y + 0x10, 3);
#else
        for (i = 0; i < gSpeciesNamePlaces[id].length; i++) {
            Text_DrawGlyph(gSpeciesNames[id][i], gSpeciesNamePlaces[id].x + x + i * 8, y + 0x10, 3);
        }
        Text_DrawGlyph(0x5A7, gSpeciesNamePlaces[id].x + x + gSpeciesNamePlaces[id].length * 8, y + 0x10, 3);
        type = gRosterForms[n].type;
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gTypeNames[type][j],
                           gSpeciesNamePlaces[id].x + x + gSpeciesNamePlaces[id].length * 8 + (s16)(j * 8 + 8),
                           y + 0x10, 3);
        }
#endif
        Text_DrawNumber(gRosterStats[n].hp, x + STAT_X, y + 0x20, 3);
        Text_DrawNumber(Team_CalcStat(0, n), x + STAT_X, y + 0x30, 3);
        Text_DrawNumber(gRosterStats[n].speed, x + STAT_X, y + 0x40, 3);
        Text_DrawNumber(gRosterStats[n].special, x + STAT_X, y + 0x50, 3);
        Text_DrawNumber(gRosterStats[n].attacks, x + STAT_X - 8, y + 0x60, 2);
        j = gRosterForms[n].reflector;
        Text_DrawNumber(gReflectorStats[j].rate, x + STAT_X - 0x10, y + 0x70, 3);
        Text_DrawNumber(gReflectorStats[j].charges, x + STAT_X - 8, y + 0x80, 2);
    }

    if (flags & 0x20) {
        for (i = 0; i < END_LEN; i++) {
            Text_DrawGlyph(gTeamReadyText[i], i * GLYPH_W + END_X + p * 0xA0, 0xC0, 3);
        }
    }
    return ret;
}

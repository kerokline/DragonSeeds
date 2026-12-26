#include "sm.h"

void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void Num_SplitDigits(s32 *arg0, s32 *arg1);

#ifdef VERSION_JP
/* JP 0x800B2E78. JP has an older layout: other x offsets and tile sizes,
 * one tile less in the arg8 block, and one tile for unk8 != 0 in the arg6
 * block (logic). */
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    s32 buf[8];
    s32 n;

    WIDE_ANCHOR(WIDE_LEFT);
    if (arg10 < 3) {
        s32 y;

        y = arg2 + arg10 * 0x30;
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 4, gTournamentPanelRects[48][0], gTournamentPanelRects[48][1], gTournamentPanelRects[48][2], gTournamentPanelRects[48][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x50, y + 4, gTournamentPanelRects[49][0], gTournamentPanelRects[49][1], gTournamentPanelRects[49][2], gTournamentPanelRects[49][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x40, y + 0x18, gTournamentPanelRects[50][0], gTournamentPanelRects[50][1], gTournamentPanelRects[50][2], gTournamentPanelRects[50][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    if (arg8 <= 0) {
        if (gBattleCtx[5] >= 2) {
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x30, arg2 + arg8 * 0x30 + 0x18, gTournamentPanelRects[46][0], gTournamentPanelRects[46][1], gTournamentPanelRects[46][2], gTournamentPanelRects[46][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        } else {
            s32 y;

            y = arg2 + arg8 * 0x30 + 0x18;
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x30, y, 0x10, 0x18, gTournamentPanelRects[7][2] + (gBattleCtx[5] + 1) * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x40, y, gTournamentPanelRects[9][0], gTournamentPanelRects[9][1], gTournamentPanelRects[9][2], gTournamentPanelRects[9][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        }
    }
    if (arg9 < 3) {
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x28, arg2 + arg9 * 0x30 + 4, gTournamentPanelRects[47][0], gTournamentPanelRects[47][1], gTournamentPanelRects[47][2], gTournamentPanelRects[47][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    if (arg6 < 3) {
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + gTournamentClassPlaces[gBattleCtx[2]][0], arg2 + arg6 * 0x30 + arg7, gTournamentPanelRects[gBattleCtx[2]][0], gTournamentPanelRects[gBattleCtx[2]][1], gTournamentPanelRects[gBattleCtx[2]][2], gTournamentPanelRects[gBattleCtx[2]][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        if (gBattleCtx[2] == 0) {
            if (gBattleCtx[3] != 0) {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x20, 0x18, 0x40, 0x60, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, gTournamentPanelRects[7][2] + gBattleCtx[3] * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            } else if (D_8010D230[5] == 0) {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x50, 0x18, 0x80, 0x30, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            } else {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x4C, arg2 + arg6 * 0x30 + arg7, 0x40, 0x18, 0x50, 0x78, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            }
        } else {
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + gTournamentClassPlaces[gBattleCtx[2]][0] + gTournamentClassPlaces[gBattleCtx[2]][1], arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, gTournamentPanelRects[5][2] + gBattleCtx[3] * 16, gTournamentPanelRects[5][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
    }
    if (arg5 < 3) {
        s32 w;

        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x18, arg2 + arg5 * 0x30 + 4, gTournamentPanelRects[10][0], gTournamentPanelRects[10][1], gTournamentPanelRects[10][2], gTournamentPanelRects[10][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        w = 0x300;
        if (D_8010D230[8] < 8) {
            w = 0x340;
        }
        Sprite_Set(5, 0, w, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2], arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][0], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][1], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][2], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        Sprite_Set(5, 0, 0x300, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2] + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2 + 1], arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[11][0], gTournamentPanelRects[11][1], gTournamentPanelRects[11][2], gTournamentPanelRects[11][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        Sprite_Set(5, 0, 0x300, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2] + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2 + 1] + 0x10, arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[D_8010D230[9] + 12][0], gTournamentPanelRects[D_8010D230[9] + 12][1], gTournamentPanelRects[D_8010D230[9] + 12][2], gTournamentPanelRects[D_8010D230[9] + 12][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
    }
    if (arg3 < 3) {
        s32 y;

        y = arg2 + arg3 * 0x30;
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 4, gTournamentPanelRects[6][0], gTournamentPanelRects[6][1], gTournamentPanelRects[6][2], gTournamentPanelRects[6][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        n = arg4;
        Num_SplitDigits(&n, buf);
        for (n = 0; n < 5; n++) {
            if (n == 0 && buf[3] == 0) continue;
            if (n == 1 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 2 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 3 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x18 + n * 16, arg2 + arg3 * 0x30 + 0x18, 0x10, 0x18, gTournamentPanelRects[7][2] + buf[n + 3] * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg3 * 0x30 + 0x18, gTournamentPanelRects[8][0], gTournamentPanelRects[8][1], gTournamentPanelRects[8][2], gTournamentPanelRects[8][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    for (n = 0; n < arg0; n++) {
        Sprite_Set(5, 0, 0x380, 0x1B0, 0, arg1, arg2 + n * 0x30, 0xA0, 0x30, 0, 0x1B0, 0x390, 0x1E4);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
#else
/* US 0x800B4E2C */
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    s32 buf[8];
    s32 n;

    WIDE_ANCHOR(WIDE_LEFT);
    if (arg10 < 3) {
        s32 y;

        y = arg2 + arg10 * 0x30;
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 4, gTournamentPanelRects[48][0], gTournamentPanelRects[48][1], gTournamentPanelRects[48][2], gTournamentPanelRects[48][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x38, y + 4, gTournamentPanelRects[49][0], gTournamentPanelRects[49][1], gTournamentPanelRects[49][2], gTournamentPanelRects[49][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x10, y + 0x10, gTournamentPanelRects[50][0], gTournamentPanelRects[50][1], gTournamentPanelRects[50][2], gTournamentPanelRects[50][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    if (arg8 <= 0) {
        if (gBattleCtx[5] >= 2) {
            s32 y;

            y = arg2 + arg8 * 0x30;
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 0x18, gTournamentPanelRects[46][0], gTournamentPanelRects[46][1], gTournamentPanelRects[46][2], gTournamentPanelRects[46][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x38, y + 0x18, gTournamentPanelRects[9][0], gTournamentPanelRects[9][1], gTournamentPanelRects[9][2], gTournamentPanelRects[9][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        } else {
            {
                s32 y;

                y = arg2 + arg8 * 0x30;
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x48, y + 0x18, 0x10, 0x18, gTournamentPanelRects[7][2] + (gBattleCtx[5] + 1) * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 0x18, gTournamentPanelRects[9][0], gTournamentPanelRects[9][1], gTournamentPanelRects[9][2], gTournamentPanelRects[9][3], 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
            }
        }
    }
    if (arg9 < 3) {
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, arg2 + arg9 * 0x30 + 4, gTournamentPanelRects[47][0], gTournamentPanelRects[47][1], gTournamentPanelRects[47][2], gTournamentPanelRects[47][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    if (arg6 < 3) {
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + gTournamentClassPlaces[gBattleCtx[2]][0], arg2 + arg6 * 0x30 + arg7, gTournamentPanelRects[gBattleCtx[2]][0], gTournamentPanelRects[gBattleCtx[2]][1], gTournamentPanelRects[gBattleCtx[2]][2], gTournamentPanelRects[gBattleCtx[2]][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        if (gBattleCtx[2] != 0) {
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + gTournamentClassPlaces[gBattleCtx[2]][0] + gTournamentPanelRects[gBattleCtx[2]][0], arg2 + arg6 * 0x30 + arg7, 0x30, 0x18, 0x30, 0, 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
        if (gBattleCtx[2] == 0) {
            if (gBattleCtx[3] != 0) {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x20, 0x18, 0x40, 0x60, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x54, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, gTournamentPanelRects[7][2] + gBattleCtx[3] * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            } else if (D_8010D230[5] == 0) {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x40, 0x18, 0x50, 0x30, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            } else {
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x38, arg2 + arg6 * 0x30 + arg7, 0x50, 0x18, 0x90, 0x30, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
                Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x18, arg2 + arg6 * 0x30 + arg7 + 0x10, 0x40, 0x18, 0x50, 0x78, 0x380, 0x1E5);
                GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
            }
        } else {
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + gTournamentClassPlaces[gBattleCtx[2]][0] + gTournamentPanelRects[gBattleCtx[2]][0] + 0x30, arg2 + arg6 * 0x30 + arg7, 0x10, 0x18, gTournamentPanelRects[5][2] + gBattleCtx[3] * 16, gTournamentPanelRects[5][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
    }
    if (arg5 < 3) {
        s32 w;

        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, arg2 + arg5 * 0x30 + 4, gTournamentPanelRects[10][0], gTournamentPanelRects[10][1], gTournamentPanelRects[10][2], gTournamentPanelRects[10][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        w = 0x300;
        if (D_8010D230[8] < 8) {
            w = 0x340;
        }
        Sprite_Set(5, 0, w, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2], arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][0], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][1], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][2], gTournamentPanelRects[D_8010D230[8] * 3 + 16 + D_8010D230[7]][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        Sprite_Set(5, 0, 0x300, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2] + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2 + 1], arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[11][0], gTournamentPanelRects[11][1], gTournamentPanelRects[11][2], gTournamentPanelRects[11][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        Sprite_Set(5, 0, 0x300, 0x100, 0, arg1 + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2] + gOpponentNamePlaces[D_8010D230[8]][D_8010D230[7] * 2 + 1] + 0x10, arg2 + arg5 * 0x30 + 0x18,
                      gTournamentPanelRects[D_8010D230[9] + 12][0], gTournamentPanelRects[D_8010D230[9] + 12][1], gTournamentPanelRects[D_8010D230[9] + 12][2], gTournamentPanelRects[D_8010D230[9] + 12][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
    }
    if (arg3 < 3) {
        s32 y;

        y = arg2 + arg3 * 0x30;
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 8, y + 4, gTournamentPanelRects[6][0], gTournamentPanelRects[6][1], gTournamentPanelRects[6][2], gTournamentPanelRects[6][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        n = arg4;
        Num_SplitDigits(&n, buf);
        for (n = 0; n < 5; n++) {
            if (n == 0 && buf[3] == 0) continue;
            if (n == 1 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 2 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            if (n == 3 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0) continue;
            Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x18 + n * 16, arg2 + arg3 * 0x30 + 0x18, 0x10, 0x18, gTournamentPanelRects[7][2] + buf[n + 3] * 16, gTournamentPanelRects[7][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
        Sprite_Set(5, 0, 0x340, 0x100, 0, arg1 + 0x68, arg2 + arg3 * 0x30 + 0x18, gTournamentPanelRects[8][0], gTournamentPanelRects[8][1], gTournamentPanelRects[8][2], gTournamentPanelRects[8][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
    }
    for (n = 0; n < arg0; n++) {
        Sprite_Set(5, 0, 0x390, 0x170, 0, arg1, arg2 + n * 0x30, 0xA8, 0x30, 0x40, 0x70, 0x390, 0x1E4);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
#endif

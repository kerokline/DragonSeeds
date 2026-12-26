#include "vs.h"

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, void *arg1, s32 arg2);
void Ai_PickCommands(s32 p, s32 slot, s32 mood);

#ifdef VERSION_JP
/* JP draws a help panel when bit 4 of gBattleFlags is set. Its rectangle
 * table has no known US twin. */
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

/* JP 0x800B84B0. An older battle phase: one key table for both players,
 * a help panel toggle, and the arrow sprites at fixed places. */
void Battle_EnterCommands(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 n[2];
    s32 pad;

    if (gBattlePhase < 0) {
        gCommandInput[0][0] = -1;
        gCommandInput[0][1] = -1;
        gCommandInput[1][0] = -1;
        gCommandInput[1][1] = -1;
        gFighterStats[0].unk34 = -1;
        gFighterStats[1].unk34 = -1;
        gBattlePhase &= 0x7FFFFFFF;
        gCamOrbitMotion = 0;
        gBattleState[1] = gBattleTimeLimits[gBattleOptions[2]] * 30;
        gBattleState[26] = 30;
        gBattleState[17] = 0;
        gBattleState[27] = 0;
        gBattleState[15] = gBattleState[2] + (gBattleState[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (gCommandInput[0][0] != -1) {
        n[0] = 1;
    }
    if (gCommandInput[1][0] != -1) {
        n[1] = 1;
    }
    if (gBattleFlags & 0x20) {
        if (gCommandInput[0][1] == -1) {
            s32 key = (u16)gPadPressed;

            for (i = 0; i < 7; i++) {
                if (key == gCommandButtons[0][i]) {
                    gCommandInput[0][n[0]] = gButtonCommands[i];
                    gSeRequest[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == gCommandButtons[0][7]) {
            if (gCommandInput[0][1] == -1) {
                n[0]--;
            }
            gCommandInput[0][n[0]] = -1;
            gSeRequest[0] = 4;
        }
    }
    if (gBattleFlags & 0x40) {
        if (gCommandInput[1][1] == -1) {
            s32 key = gPadPressed & 0xFFFF0000;

            for (i = 0; i < 7; i++) {
                if (key == (gCommandButtons[0][i] << 16)) {
                    gCommandInput[1][n[1]] = gButtonCommands[i];
                    gSeRequest[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (gCommandButtons[0][7] << 16)) {
            if (gCommandInput[1][1] == -1) {
                n[1]--;
            }
            gCommandInput[1][n[1]] = -1;
            gSeRequest[1] = 4;
        }
    }
    if (--gBattleState[26] < 0) {
        p = gFighterStatus[0].unk0 < gFighterStatus[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(gBattleFlags & gPadControlBits[p])) {
                gAiMood[p] = 0;
                i = gFighterStatus[p].unk0 * 100 / gFighterStats[p].unkC;
                if (gBattleSetup.unk2 == 0) {
                    if (i < 80 || gBattleState[0] < 1800) {
                        gAiMood[0] = 0;
                        gAiMood[1] = 1;
                    }
                } else {
                    j = gFighterStatus[p ^ 1].unk0 * 100 / gFighterStats[p ^ 1].unkC;
                    if (!(i - j < gAiAheadGaps[gAiSettings[0]])) {
                        gAiMood[p] = 2;
                    }
                    if (j - i >= gAiBehindGaps[gAiSettings[0]] || i < gAiLowHpLimits[gAiSettings[0]]
                        || gFighterStatus[p].unk1C >= 3) {
                        gAiMood[p] = 1;
                    }
                }
                Ai_PickCommands(p, n[p], gAiMood[p]);
            }
            p ^= 1;
        }
    }
    pad = gPadPressed;
    switch (gBattleSetup.unk2) {
    case 0:
    case 1:
        pad &= 0xFFFF;
        break;
    case 3:
        pad = 0;
        break;
    }
    if ((pad & 0x08000800) && gBattleSetup.unk2 != 0) {
        gAiMood[0] = -1;
        gAiMood[1] = -1;
        gBattlePhase = 0x80000007;
    }
    if (pad & 0x01000100) {
        gBattleFlags ^= 4;
    }
    if (gBattleState[1] >= 0 && --gBattleState[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (gCommandInput[i][j] == -1) {
                    gCommandInput[i][j] = 6;
                }
            }
        }
    }
    if (gBattleSetup.unk2 == 0 && !(gBattleFlags & 0x20000)) {
        i = gBattleState[27] >> 16;
        Tex_SetSprite(gHelpPanelTexIds[gBattleTurn][i], &gSprites[0], 0, 0);
        gSprites[0].x = gHelpPanelSprites[gBattleTurn][i].a.x;
        gSprites[0].y = gHelpPanelSprites[gBattleTurn][i].a.y;
        gSprites[0].w = gHelpPanelSprites[gBattleTurn][i].a.w;
        gSprites[0].h = gHelpPanelSprites[gBattleTurn][i].a.h;
        gSprites[0].u += gHelpPanelSprites[gBattleTurn][i].a.u;
        gSprites[0].v += gHelpPanelSprites[gBattleTurn][i].a.v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        Tex_SetSprite(2, &gSprites[0], 0, 0);
        gSprites[0].x = gHelpPanelSprites[gBattleTurn][i].b.x;
        gSprites[0].y = gHelpPanelSprites[gBattleTurn][i].b.y;
        gSprites[0].w = gHelpPanelSprites[gBattleTurn][i].b.w;
        gSprites[0].h = gHelpPanelSprites[gBattleTurn][i].b.h;
        gSprites[0].u += gHelpPanelSprites[gBattleTurn][i].b.u;
        gSprites[0].v += gHelpPanelSprites[gBattleTurn][i].b.v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        gBattleState[27]++;
        if ((gBattleState[27] & 0xFFFF) >= 150) {
            gBattleState[27] = (gBattleState[27] ^ 0x10000) & 0xF0000;
        }
        if (gBattleTurn == 1 && i == 0) {
            Tex_SetSprite(0, &gSprites[0], 1, 0);
            gSprites[0].u = 0;
            gSprites[0].x = -0x68;
            gSprites[0].y = -0x20;
            gSprites[0].w = 0x40;
            gSprites[0].h = 0x18;
            gSprites[0].v = 0x80;
            gSprites[0].cy += 2;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
            gSprites[0].attribute = 0x50000000;
            gSprites[0].u = 0x40;
            gSprites[0].x = -0x58;
            gSprites[0].y = -0x18;
            gSprites[0].w = 0x20;
            gSprites[0].h = 8;
            gSprites[0].v = 0x90;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
            Tex_SetSprite(0, &gSprites[0], 1, 1);
            gSprites[0].x = -0x5E;
            gSprites[0].y = -0x1C;
            gSprites[0].w = 0x10;
            gSprites[0].h = 0x10;
            gSprites[0].u = 0xC0;
            gSprites[0].v = 0x70;
            gSprites[0].cy += 4;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
            gSprites[0].x = -0x43;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
    }
    if (gBattleFlags & 4) {
        Box_Set(gActiveBuffer, 0x60000000, -0x5F, 0x25, 0xBE, 0x3E, 0x96, 0x32, 0);
        GsSortBoxFill(&gBoxes[gActiveBuffer], &gOt0[gActiveBuffer], 2);
        Tex_SetSprite(6, &gSprites[0], 0, 0);
        {
            u16 x = D_8009E324[D_800EDBF0].x;
            u16 y = D_8009E324[D_800EDBF0].y;
            u16 w = D_8009E324[D_800EDBF0].w;
            u16 h = D_8009E324[D_800EDBF0].h;
            u8 u = D_8009E324[D_800EDBF0].u;
            u8 v = D_8009E324[D_800EDBF0].v;

            gSprites[0].x = x;
            gSprites[0].y = y;
            gSprites[0].w = w;
            gSprites[0].h = h;
            gSprites[0].u = u;
            gSprites[0].v = v;
        }
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
    }
    if (gCommandInput[0][1] > 0 && gCommandInput[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            gCommands[i][0] = gCommandInput[i][0];
            gCommands[i][1] = gCommandInput[i][1];
            if (gAiMood[i] == 2) {
                gFighterStatus[i].unk1C++;
            } else {
                gFighterStatus[i].unk1C = 0;
            }
        }
        gBattleState[1] = -1;
        gBattlePhase = 0x80000004;
        gBattleTurn++;
        if (gBattleTurn >= 2) {
            gBattleFlags |= 0x20000;
        }
        if (gBattleSetup.unk2 == 1) {
            gRoundLog[gRoundLogIndex].a = gBattleState[0];
            gRoundLog[gRoundLogIndex].b = gFighterStatus[0].unk0;
            gRoundLog[gRoundLogIndex].c = gFighterStatus[1].unk0;
            gRoundLog[gRoundLogIndex].d = gCommands[0][0];
            gRoundLog[gRoundLogIndex].e = gCommands[0][1];
            gRoundLog[gRoundLogIndex].f = gBattleState[2];
            gRoundLog[gRoundLogIndex].g = gFighterStats[0].unk4;
            gRoundLog[gRoundLogIndex].h = gFighterStats[1].unk4;
            gRoundLogIndex++;
            if (gRoundLogIndex >= 100) {
                gRoundLogIndex = 0;
            }
        }
    }
}
#else
/* US 0x800BA3B4 */
void Battle_EnterCommands(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 hp2;
    s32 n[2];
    s32 pad;
    s32 px;
    s32 py;

    if (gBattlePhase < 0) {
        gCommandInput[0][0] = -1;
        gCommandInput[0][1] = -1;
        gCommandInput[1][0] = -1;
        gCommandInput[1][1] = -1;
        gFighterStats[0].unk34 = -1;
        gFighterStats[1].unk34 = -1;
        gBattlePhase &= 0x7FFFFFFF;
        gCamOrbitMotion = 0;
        gBattleState[26] = 30;
        gBattleState[17] = 0;
        gBattleState[27] = 0;
        gBattleState[1] = gBattleTimeLimits[gBattleOptions[2]] * 30;
        gBattleState[15] = gBattleState[2] + (gBattleState[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (gCommandInput[0][0] != -1) {
        n[0] = 1;
    }
    if (gCommandInput[1][0] != -1) {
        n[1] = 1;
    }
    if (gBattleFlags & 0x20) {
        if (gCommandInput[0][1] == -1) {
            j = (u16)gPadPressed;
            for (i = 0; i < 7; i++) {
                if (j == gCommandButtons[gOptions.unk4[0]][i]) {
                    gCommandInput[0][n[0]] = gButtonCommands[i];
                    gSeRequest[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == gCommandButtons[gOptions.unk4[0]][7]) {
            if (gCommandInput[0][1] == -1) {
                n[0]--;
            }
            gCommandInput[0][n[0]] = -1;
            gSeRequest[0] = 4;
        }
    }
    if (gBattleFlags & 0x40) {
        if (gCommandInput[1][1] == -1) {
            for (i = 0; i < 7; i++) {
                if ((gPadPressed & 0xFFFF0000) == (gCommandButtons[gOptions.unk4[1]][i] << 16)) {
                    gCommandInput[1][n[1]] = gButtonCommands[i];
                    gSeRequest[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (gCommandButtons[gOptions.unk4[1]][7] << 16)) {
            if (gCommandInput[1][1] == -1) {
                n[1]--;
            }
            gCommandInput[1][n[1]] = -1;
            gSeRequest[1] = 4;
        }
    }
    if (--gBattleState[26] < 0) {
        p = gFighterStatus[0].unk0 < gFighterStatus[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(gBattleFlags & gPadControlBits[p])) {
                gAiMood[p] = 0;
                i = gFighterStatus[p].unk0 * 100 / gFighterStats[p].unkC;
                if (gBattleSetup.unk2 == 0) {
                    if (i < 80 || gBattleState[0] < 1800) {
                        gAiMood[0] = 0;
                        gAiMood[1] = 1;
                    }
                } else {
                    hp2 = gFighterStatus[p ^ 1].unk0 * 100 / gFighterStats[p ^ 1].unkC;
                    if (!(i - hp2 < gAiAheadGaps[gAiSettings[0]])) {
                        gAiMood[p] = 2;
                    }
                    if (hp2 - i >= gAiBehindGaps[gAiSettings[0]] || i < gAiLowHpLimits[gAiSettings[0]]
                        || gFighterStatus[p].unk1C >= 3) {
                        gAiMood[p] = 1;
                    }
                }
                Ai_PickCommands(p, n[p], gAiMood[p]);
            }
            p ^= 1;
        }
    }
    pad = gBattlePadPressed;
    if (pad & 0x08000800) {
        gAiMood[0] = -1;
        gAiMood[1] = -1;
        gBattlePhase = 0x80000007;
        gBattleState[19] = 3;
        if (pad & 0x08000000) {
            gBattleState[19] = 4;
        }
    }
    if (gBattleState[1] >= 0 && --gBattleState[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (gCommandInput[i][j] == -1) {
                    gCommandInput[i][j] = 6;
                }
            }
        }
    }
    if (gBattleSetup.unk2 == 0 && !(gBattleFlags & 0x20000)) {
        i = gBattleState[27] >> 16;
        Tex_SetSprite(gHelpPanelTexIds[gBattleTurn][i], &gSprites[0], 0, 0);
        gSprites[0].x = gHelpPanelSprites[gBattleTurn][i].a.x;
        gSprites[0].y = gHelpPanelSprites[gBattleTurn][i].a.y;
        gSprites[0].w = gHelpPanelSprites[gBattleTurn][i].a.w;
        gSprites[0].h = gHelpPanelSprites[gBattleTurn][i].a.h;
        gSprites[0].u += gHelpPanelSprites[gBattleTurn][i].a.u;
        gSprites[0].v += gHelpPanelSprites[gBattleTurn][i].a.v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        Tex_SetSprite(2, &gSprites[0], 0, 0);
        gSprites[0].x = gHelpPanelSprites[gBattleTurn][i].b.x;
        gSprites[0].y = gHelpPanelSprites[gBattleTurn][i].b.y;
        gSprites[0].w = gHelpPanelSprites[gBattleTurn][i].b.w;
        gSprites[0].h = gHelpPanelSprites[gBattleTurn][i].b.h;
        gSprites[0].u += gHelpPanelSprites[gBattleTurn][i].b.u;
        gSprites[0].v += gHelpPanelSprites[gBattleTurn][i].b.v;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        gBattleState[27]++;
        if ((gBattleState[27] & 0xFFFF) >= 150) {
            gBattleState[27] = (gBattleState[27] ^ 0x10000) & 0xF0000;
        }
        if (gBattleTurn == 1 && i == 0) {
            Tex_SetSprite(0, &gSprites[0], 1, 0);
            px = gHelpPanelSprites[1][0].a.x;
            py = gHelpPanelSprites[1][0].a.y;
            gSprites[0].u = 0;
            gSprites[0].w = 0x40;
            gSprites[0].h = 0x18;
            gSprites[0].v = 0x80;
            gSprites[0].x = px + 0xC;
            gSprites[0].y = py;
            gSprites[0].cy += 2;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
            gSprites[0].attribute = 0x50000000;
            gSprites[0].u = 0x40;
            gSprites[0].x = px + 0x1C;
            gSprites[0].y = py + 8;
            gSprites[0].w = 0x20;
            gSprites[0].h = 8;
            gSprites[0].v = 0x90;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
            Tex_SetSprite(0, &gSprites[0], 1, 1);
            gSprites[0].x = px + 0x16;
            gSprites[0].w = 0x10;
            gSprites[0].h = 0x10;
            gSprites[0].u = 0xC0;
            gSprites[0].y = py + 4;
            gSprites[0].v = 0x70;
            gSprites[0].cy += 4;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
            gSprites[0].x = px + 0x31;
            GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
        }
    }
    if (gCommandInput[0][1] > 0 && gCommandInput[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            gCommands[i][0] = gCommandInput[i][0];
            gCommands[i][1] = gCommandInput[i][1];
            if (gAiMood[i] == 2) {
                gFighterStatus[i].unk1C++;
            } else {
                gFighterStatus[i].unk1C = 0;
            }
        }
        gBattleState[1] = -1;
        gBattlePhase = 0x80000004;
        gBattleTurn++;
        if (gBattleTurn >= 2) {
            gBattleFlags |= 0x20000;
        }
        if (gBattleSetup.unk2 == 1) {
            gRoundLog[gRoundLogIndex].a = gBattleState[0];
            gRoundLog[gRoundLogIndex].b = gFighterStatus[0].unk0;
            gRoundLog[gRoundLogIndex].c = gFighterStatus[1].unk0;
            gRoundLog[gRoundLogIndex].d = gCommands[0][0];
            gRoundLog[gRoundLogIndex].e = gCommands[0][1];
            gRoundLog[gRoundLogIndex].f = gBattleState[2];
            gRoundLog[gRoundLogIndex].g = gFighterStats[0].unk4;
            gRoundLog[gRoundLogIndex].h = gFighterStats[1].unk4;
            gRoundLogIndex++;
            if (gRoundLogIndex >= 100) {
                gRoundLogIndex = 0;
            }
        }
    }
}
#endif

#include "common.h"

extern s32 gBattlePhase;
extern s32 gCamMode;
extern s32 gCommands[][2];
extern s32 gBattleRound;
extern s32 D_8008D610[];
extern s32 gCamOrbitMotion;

/* US 0x800C1184 */
void Cam_SelectMode(s32 arg0) {
    s32 i;

    if ((gBattlePhase & 0xFFFF) == 6) {
        return;
    }
    switch (arg0) {
    case 0:
        gCamMode = 0;
        if (gCommands[0][gBattleRound] == 4 && gCommands[1][gBattleRound] == 4) {
            gCamMode = 1;
        } else {
            for (i = 0; i < 2; i++) {
                if (gCommands[i][gBattleRound] == 4) {
                    if (D_8008D610[2] == 0 && gCommands[i ^ 1][gBattleRound] == 1) {
                        gCamMode = i + 1;
                    }
                    if (D_8008D610[2] == 1 && gCommands[i ^ 1][gBattleRound] == 2) {
                        gCamMode = i + 13;
                    }
                }
            }
        }
        if (gCamMode == 0) {
            gCamOrbitMotion = 1;
        }
        break;
    case 1:
        if (gCommands[0][gBattleRound] == 4 && gCommands[1][gBattleRound] == 4) {
            gCamMode = 2;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            if (gCommands[i ^ 1][gBattleRound] == 4 && gCommands[i][gBattleRound] == 5) {
                gCamMode = i + 3;
            }
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            if (D_8008D610[2] == 1 && gCommands[i][gBattleRound] == 1) {
                gCamMode = i + 3;
            }
        }
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            if (D_8008D610[2] == 2 && gCommands[i][gBattleRound] == 2) {
                gCamMode = i + 3;
            }
        }
        break;
    case 5:
        gCamMode = 0;
        gCamOrbitMotion = 1;
        break;
    }
}

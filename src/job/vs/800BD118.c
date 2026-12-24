#include "vs.h"
#include "ps1_addr.h"

/* US 0x800BD118 */
void Battle_End(void) {
    s32 i;
    s32 j;

    if (gBattlePhase < 0) {
        if (gBattleFlags & 0x1000000) {
            D_800EDBA0 = 0x708;
        }
        gModelRots[0].vy = 0x800;
        gModelRots[1].vy = 0;
        gBattlePhase &= 0x7FFFFFFF;
        D_8008D610[21] = 0x80000001;
        D_800884A4 = -1;
        gBattleFlags &= ~0x600;
        gEvadeState = 0;
        if (gBattleSetup.unk2 == 2) {
            if (gBattleFlags & 0x8000) {
                D_8008D610[21] = 0x80000002;
            } else {
                D_8008D610[21] = 0x80000003;
            }
        }
    }
    D_800EE0D0 = gBattleEndFuncs[PS1_INDEX(D_8008D610[21])];
    D_800EE0D0();
    for (i = 0; i < 2; i++) {
        if (gFighterAnim[i].unk0 == 8 &&
            gFighterAnim[i].unk4 == D_800C8E74[D_800EE5B8[i].unk38][D_800EE5B8[i].unk3C]) {
            gSeRequest[i] = D_800C8E64[i];
            gFxSeq[i] = 0x8002;
            for (j = 0; j < 4; j++) {
                gFxAction[j][i] = 0;
            }
            if (!(gBattleFlags & 0x2000000)) {
                gBattleFlags |= 0x2000000;
                gFlashMode = 1;
                gFlashStep = 0x18;
                gFlashLevel = 0xFF;
            }
        }
    }
}

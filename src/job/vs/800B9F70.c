#include "vs.h"

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);

/* US 0x800B9F70 */
void Battle_Intro(void) {
    s32 s;
    s32 t;

    if (gBattlePhase < 0) {
        gBattlePhase &= 0x7FFFFFFF;
        gBattleFlags |= 0x10000;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gBattleState[20] = 0;
        gBattleState[21] = 0;
        gCamView.vpx = 0;
        gCamView.vpy = -0x7D0;
        gCamView.vry = -0x7D0;
        gCamView.vpz = 0;
        gCamView.vrx = 0;
        gCamView.vrz = 0xBB8;
        gBattleState[24] = 0xFFFE0C00;
        gBattleState[23] = 0x8D4 - gFighterAnim[1].unk10;
        if (gBattleSetup.unk2 == 2) {
            gBattleState[21] = 3;
            gBattleState[24] = (0x104 - gFighterAnim[1].unk10) << 6;
        }
    }
    /* REFACTOR(view): retail reads the low half of the word. */
    switch (*(u16 *)&gBattleState[21]) {
    case 0: {
        s32 t0;

        gCamMode = 0xB;
        t = gBattleState[24] + gBattleState[23];
        gBattleState[24] = t;
        t0 = t >> 6;
        gCamView.vpy = t0;
        gCamView.vry = t0;
        if (++gBattleState[20] >= 0x40) {
            gBattleState[21] = 1;
            gBattleState[20] = 0;
            gBattleState[23] = -t0 - ((gFighterAnim[0].unk10 + gFighterAnim[1].unk10) >> 1);
        }
        break;
    }
    case 1:
        gBattleState[24] += gBattleState[23];
        gCamView.vpx += 0x1C;
        gCamView.vpy = gBattleState[24] >> 6;
        gCamView.vpz -= 0x3D;
        gCamView.vry = gBattleState[24] >> 6;
        gCamView.vrz -= 0x2F;
        if (++gBattleState[20] >= 0x40) {
            gCamView.vpx = 0x715;
            gCamView.vpz = -0xF76;
            gCamView.vrx = 0;
            gCamView.vrz = 0;
            gBattleState[21] = 2;
            gBattleState[20] = 0;
            gCamView.vry = gCamView.vpy = -(gFighterAnim[0].unk10 + gFighterAnim[1].unk10) >> 1;
        }
        break;
    case 2:
        gCamMode = 0;
        s = gBattleState[20] >= 0x1E;
        Tex_SetSprite(3, &gSprites[0], 0, 0);
        gSprites[0].x = D_8009E2F4[s].unk0;
        gSprites[0].y = D_8009E2F4[s].unk2;
        gSprites[0].w = D_8009E2F4[s].unk4;
        gSprites[0].h = D_8009E2F4[s].unk6;
        gSprites[0].u += D_8009E2F4[s].unk8;
        gSprites[0].v += D_8009E2F4[s].unkA;
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 2);
        if (++gBattleState[20] >= 0x3C) {
            gBattlePhase = 0x80000003;
            gBattleFlags |= 0x80;
        }
        break;
    case 3: {
        s32 t3;

        gCamMode = 0xB;
        gCamView.vpx = 0;
        gCamView.vpz = 0x1F4;
        gCamView.vrz = -0xBB8;
        gCamView.vrx = 0;
        t3 = 0x104 - gFighterAnim[0].unk10;
        gCamView.vpy = t3;
        gCamView.vry = t3;
        if (++gBattleState[20] >= 0x2E) {
            gBattleState[21] = 4;
            gBattleState[20] = 0;
        }
        break;
    }
    case 4: {
        gCamMode = 0xB;
        gCamView.vpx = 0;
        gCamView.vrz = 0xBB8;
        gCamView.vpz = 0;
        gCamView.vrx = 0;
        t = 0x104 - gFighterAnim[1].unk10;
        gCamView.vpy = t;
        gCamView.vry = t;
        if (++gBattleState[20] >= 0x10) {
            gBattleState[21] = 1;
            gBattleState[20] = 0;
            gBattleState[23] = -t - ((gFighterAnim[0].unk10 + gFighterAnim[1].unk10) >> 1);
        }
        break;
    }
    }
}

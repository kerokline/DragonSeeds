#include "vs.h"

void Model_MoveTexRows(s32 *arg0);
void GsMapModelingData(u32 *arg0);
void GsLinkObject4(u32 *arg0, GsDOBJ2 *arg1, s32 arg2);
void Fx_Init(s32 arg0, u8 *arg1);

/* US 0x800BF9E8 */
void Fighter_InitModels(void) {
    s32 i;
    s32 j;
    u32 *tmd;
    GsDOBJ2 *o;

    Model_MoveTexRows(PS1_ADDR(0x80158DA8));
    Model_MoveTexRows(PS1_ADDR(0x801660A8));
    Model_MoveTexRows(PS1_ADDR(0x80166AE8));
    Model_MoveTexRows(PS1_ADDR(0x80167028));
    for (i = 0; i < 2; i++) {
        tmd = gFighterModelData[i];
        tmd++;
        GsMapModelingData(tmd);
        tmd++;
        gModelPartCount = *tmd++;
        for (j = 0; j < gModelPartCount; j++) {
            GsLinkObject4(tmd, &D_8008BB58[i][j], j);
        }
        for (j = 0, o = D_8008BB58[i]; j <= gModelPartCount; j++) {
            o->coord2 = &gModelPartCoords[i][j];
            o->attribute = 0x80000000;
            o++;
        }
        gFighterPartCounts[i] = gFighterModelData[i][2];
        for (j = 0; j < gFighterPartCounts[i]; j++) {
            D_8008BB58[i][j].attribute &= 0x7FFFFFFF;
        }
        if (gVirtualBattle == 1 && i == gVirtualBattle) {
            D_8008BB58[i][j - 1].attribute = 0x80000000;
        }
        tmd = gWeaponModelData[i];
        tmd++;
        GsMapModelingData(tmd);
        /* REFACTOR(count): tmd is stepped in its own statement here and in the next two blocks. Each step is one more reference, and tmd then gets s1. */
        tmd += 2;
        GsLinkObject4(tmd, &D_8008BB58[i][0], 0);
        tmd = gWeaponModelData[i + 2];
        tmd++;
        GsMapModelingData(tmd);
        tmd += 2;
        GsLinkObject4(tmd, &D_8008BB58[i][1], 0);
        tmd = gReflectorModelData[i];
        tmd++;
        GsMapModelingData(tmd);
        tmd += 2;
        GsLinkObject4(tmd, &D_8008BB58[i][2], 0);
        gFighterAnim[i].unk0 = 0;
    }
    Fx_Init(0, PS1_ADDR(0x801A2000));
    GsMapModelingData((u32 *)PS1_ADDR(0x801B0004));
    tmd = (u32 *)PS1_ADDR(0x801B000C);
    gEffectPartCount = D_801B0008;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < gEffectPartCount; j++) {
            GsLinkObject4(tmd, &gFighterModels[i][j], j);
        }
        for (j = 0, o = gFighterModels[i]; j <= gEffectPartCount; j++) {
            o->coord2 = &gFighterEffectCoords[i][j];
            o->attribute = 0x80000000;
            o++;
        }
        for (j = 0; j < gEffectPartCount; j++) {
            gFighterModels[i][j].attribute &= 0x7FFFFFFF;
        }
    }
}

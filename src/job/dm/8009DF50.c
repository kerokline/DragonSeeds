#include "common.h"
#include "exe.h"

/* The field names are the US offsets. JP (JP disc) has another layout of
   gSave: the fields from 0x322 are 0x10 lower, the fields from 0x35A
   are 0x20 lower, and an element is 0xD80 bytes. */
#ifdef VERSION_JP
#define FIGHTER_A 0x10
#define FIGHTER_B 0x20
#define FIGHTER_SIZE 0xD80
#else
#define FIGHTER_A 0
#define FIGHTER_B 0
#define FIGHTER_SIZE 0x1000
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Pick;

typedef struct {
    u8 unk0[8];
} Stats;

typedef struct {
    u8 unk0[12];
} Move;

extern Pick gDemoDragons[];
extern Stats gDemoStats[];
extern Move D_800AA634[];
extern Move D_800AAAF0[];
extern u8 gDemoStages[];
s32 Rng_Range(s32);

/* US 0x8009DF50 (JOB/DM.X) */
void Demo_SetupBattle(void) {
    s32 res[2];
    s32 k;

    if (gDmModeState.s.unk2 != 0) {
        gDmModeState.s.unk2 = 0;
    }
    res[0] = Rng_Range(0xC);
    res[1] = Rng_Range(0xC);
    if (res[0] == res[1]) {
        res[1] = res[0] + 1;
        if (res[1] >= 0xC) {
            res[1] = 0;
        }
    }

    gSave[0].unk320[0].unk7C = gDemoDragons[res[0]].unk0;
    gSave[0].unk320[0].unk7E = gDemoDragons[res[0]].unk1;
    gSave[0].unk320[0].unk2 = gDemoDragons[res[0]].unk2;
    k = gDemoDragons[res[0]].unk3;
    gSave[0].unk320[0].unk3A = gDemoStats[k].unk0[0] + Rng_Range(0xB);
    gSave[0].unk320[0].unk46 = gDemoStats[k].unk0[1] + Rng_Range(0xB);
    gSave[0].unk320[0].unk60 = gDemoStats[k].unk0[2];
    gSave[0].unk320[0].unk64 = gDemoStats[k].unk0[3] + Rng_Range(9);
    gSave[0].unk320[0].unk62 = gDemoStats[k].unk0[4] + Rng_Range(9);
    gSave[0].unk320[0].unk6F[0].unk0 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[0].unk320[0].unk6F[1].unk0 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[0].unk320[0].unk6F[0].unk1 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[2];
    gSave[0].unk320[0].unk6F[0].unk3 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[4];
    gSave[0].unk320[0].unk6F[0].unk4 = k;
    gSave[0].unk320[0].unk6F[0].unk5 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[10];
    gSave[0].unk320[0].unk6F[1].unk1 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[2];
    gSave[0].unk320[0].unk6F[1].unk3 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[4];
    gSave[0].unk320[0].unk6F[1].unk4 = k;
    gSave[0].unk320[0].unk6F[1].unk5 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[10];

    gSave[1].unk320[0].unk7C = gDemoDragons[res[1]].unk0;
    gSave[1].unk320[0].unk7E = gDemoDragons[res[1]].unk1;
    gSave[1].unk320[0].unk2 = gDemoDragons[res[1]].unk2;
    k = gDemoDragons[res[1]].unk3;
    gSave[1].unk320[0].unk3A = gDemoStats[k].unk0[0] + Rng_Range(0xB);
    gSave[1].unk320[0].unk46 = gDemoStats[k].unk0[1] + Rng_Range(0xB);
    gSave[1].unk320[0].unk60 = gDemoStats[k].unk0[2];
    gSave[1].unk320[0].unk64 = gDemoStats[k].unk0[3] + Rng_Range(9);
    gSave[1].unk320[0].unk62 = gDemoStats[k].unk0[4] + Rng_Range(9);
    gSave[1].unk320[0].unk6F[0].unk0 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[1].unk320[0].unk6F[1].unk0 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[1].unk320[0].unk6F[0].unk1 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[2];
    gSave[1].unk320[0].unk6F[0].unk3 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[4];
    gSave[1].unk320[0].unk6F[0].unk4 = k;
    gSave[1].unk320[0].unk6F[0].unk5 = D_800AA634[gSave[0].unk320[0].unk6F[0].unk0].unk0[10];
    gSave[1].unk320[0].unk6F[1].unk1 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[2];
    gSave[1].unk320[0].unk6F[1].unk3 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[4];
    gSave[1].unk320[0].unk6F[1].unk4 = k;
    gSave[1].unk320[0].unk6F[1].unk5 = D_800AAAF0[gSave[0].unk320[0].unk6F[1].unk0].unk0[10];

    gBattleSetup.unk0 = 1;
    gBattleSetup.unk2 = 3;
    gBattleSetup.unk6 = gDemoStages[Rng_Range(3)];
    gBattleSetup.unk4 = 0;
    gBattleSetup.unk8[0] = 0;
    gBattleSetup.unk8[1] = 0;
    gBattleCtx[0] = 0;
    gBattleCtx[1] = 0;
    gBattleCtx[5] = 0;
    gBattleCtx[2] = 4;
    gBattleCtx[3] = 4;
    gBattleCtx[6] = 0;
    gBattleCtx[8] = 0;
    gBattleCtx[7] = 0;
    gBattleCtx[9] = 0;
    gBattleCtx[10] = 0;
    gBattleCtx[11] = 0;
    gBattleCtx[12] = 0;
    gDmModeState.w = 0x10004;
}

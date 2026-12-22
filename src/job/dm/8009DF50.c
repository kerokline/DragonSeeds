#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A950_t;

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
    u8 pad0[0x322 - FIGHTER_A];
    u8 unk322;
    u8 pad323[0x35A - 0x323 - (FIGHTER_B - FIGHTER_A)];
    s16 unk35A;
    u8 pad35C[0x366 - 0x35C];
    s16 unk366;
    u8 pad368[0x380 - 0x368];
    u8 unk380;
    u8 pad381;
    s16 unk382;
    s16 unk384;
    u8 pad386[0x38F - 0x386];
    u8 unk38F;
    u8 unk390;
    u8 pad391;
    u8 unk392;
    u8 unk393;
    u8 unk394;
    u8 unk395;
    u8 unk396;
    u8 pad397;
    u8 unk398;
    u8 unk399;
    u8 unk39A;
    u8 pad39B;
    s16 unk39C;
    s16 unk39E;
    u8 pad3A0[FIGHTER_SIZE - 0x3A0 + FIGHTER_B];
} Fighter;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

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

extern D_8008A950_t gDmModeState;
extern Fighter gSave[];
extern D_80084340_t gBattleSetup;
extern Pick gDemoDragons[];
extern Stats gDemoStats[];
extern Move D_800AA634[];
extern Move D_800AAAF0[];
extern u8 gDemoStages[];
extern s32 gBattleCtx[];
s32 Rng_Range(s32);

/* US 0x8009DF50 (JOB/DM.X) */
void Demo_SetupBattle(void) {
    s32 res[2];
    s32 k;

    if (gDmModeState.unk2 != 0) {
        gDmModeState.unk2 = 0;
    }
    res[0] = Rng_Range(0xC);
    res[1] = Rng_Range(0xC);
    if (res[0] == res[1]) {
        res[1] = res[0] + 1;
        if (res[1] >= 0xC) {
            res[1] = 0;
        }
    }

    gSave[0].unk39C = gDemoDragons[res[0]].unk0;
    gSave[0].unk39E = gDemoDragons[res[0]].unk1;
    gSave[0].unk322 = gDemoDragons[res[0]].unk2;
    k = gDemoDragons[res[0]].unk3;
    gSave[0].unk35A = gDemoStats[k].unk0[0] + Rng_Range(0xB);
    gSave[0].unk366 = gDemoStats[k].unk0[1] + Rng_Range(0xB);
    gSave[0].unk380 = gDemoStats[k].unk0[2];
    gSave[0].unk384 = gDemoStats[k].unk0[3] + Rng_Range(9);
    gSave[0].unk382 = gDemoStats[k].unk0[4] + Rng_Range(9);
    gSave[0].unk38F = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[0].unk395 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[0].unk390 = D_800AA634[gSave[0].unk38F].unk0[2];
    gSave[0].unk392 = D_800AA634[gSave[0].unk38F].unk0[4];
    gSave[0].unk393 = k;
    gSave[0].unk394 = D_800AA634[gSave[0].unk38F].unk0[10];
    gSave[0].unk396 = D_800AAAF0[gSave[0].unk395].unk0[2];
    gSave[0].unk398 = D_800AAAF0[gSave[0].unk395].unk0[4];
    gSave[0].unk399 = k;
    gSave[0].unk39A = D_800AAAF0[gSave[0].unk395].unk0[10];

    gSave[1].unk39C = gDemoDragons[res[1]].unk0;
    gSave[1].unk39E = gDemoDragons[res[1]].unk1;
    gSave[1].unk322 = gDemoDragons[res[1]].unk2;
    k = gDemoDragons[res[1]].unk3;
    gSave[1].unk35A = gDemoStats[k].unk0[0] + Rng_Range(0xB);
    gSave[1].unk366 = gDemoStats[k].unk0[1] + Rng_Range(0xB);
    gSave[1].unk380 = gDemoStats[k].unk0[2];
    gSave[1].unk384 = gDemoStats[k].unk0[3] + Rng_Range(9);
    gSave[1].unk382 = gDemoStats[k].unk0[4] + Rng_Range(9);
    gSave[1].unk38F = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[1].unk395 = (gDemoStats[k].unk0[5] + Rng_Range(gDemoStats[k].unk0[6])) * 2;
    gSave[1].unk390 = D_800AA634[gSave[0].unk38F].unk0[2];
    gSave[1].unk392 = D_800AA634[gSave[0].unk38F].unk0[4];
    gSave[1].unk393 = k;
    gSave[1].unk394 = D_800AA634[gSave[0].unk38F].unk0[10];
    gSave[1].unk396 = D_800AAAF0[gSave[0].unk395].unk0[2];
    gSave[1].unk398 = D_800AAAF0[gSave[0].unk395].unk0[4];
    gSave[1].unk399 = k;
    gSave[1].unk39A = D_800AAAF0[gSave[0].unk395].unk0[10];

    gBattleSetup.unk0 = 1;
    gBattleSetup.unk2 = 3;
    gBattleSetup.unk6 = gDemoStages[Rng_Range(3)];
    gBattleSetup.unk4 = 0;
    gBattleSetup.unk8 = 0;
    gBattleSetup.unkA = 0;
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
    *(s32 *)&gDmModeState = 0x10004;
}

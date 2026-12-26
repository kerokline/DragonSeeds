#include "vs.h"

/*
 * One record of gSave, 0x82 bytes, at 0x320 + idx * 0x82 + pl * 0x1000.
 * JP: 0x72 bytes, at 0x310 + idx * 0x72 + pl * 0xD80. The JP name field
 * is 0x10 bytes shorter, so each field after unk2 is 0x10 lower.
 */
typedef struct {
#ifdef VERSION_JP
    u8 pad[0x310];
#else
    u8 pad[0x320];
#endif
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 unk2;
#ifdef VERSION_JP
    /* 0x03 */ u8 pad3[0x27];
#else
    /* 0x03 */ u8 pad3[0x37];
#endif
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ u8 pad3C[0xA];
    /* 0x46 */ u16 unk46;
    /* 0x48 */ u8 pad48[0x18];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 pad61;
    /* 0x62 */ u16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0xC];
    /* 0x72 */ u8 unk72;
    /* 0x73 */ u8 pad73[3];
    /* 0x76 */ u8 unk76;
    /* 0x77 */ u8 pad77;
    /* 0x78 */ u8 unk78;
    /* 0x79 */ u8 pad79[3];
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ u8 pad80[2];
} Rec;

#ifdef VERSION_JP
#define RECI(pl, idx) ((Rec *)((u8 *)&gSave + (idx) * 0x72 + (pl) * 0xD80))
#else
#define RECI(pl, idx) ((Rec *)((u8 *)&gSave + (idx) * 0x82 + (pl) * 0x1000))
#endif

void Snd_PlayXa(s32 arg0);
s32 rand(void);
void Battle_InitCoords(void);
void Cam_Init(void);
void Battle_InitLights(void);
void Battle_InitArenaPolys(void);
void Fighter_SetAnim(s32 arg0, s32 arg1);
void FntLoad(s32 arg0, s32 arg1);
s32 FntOpen(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b);
void SetDumpFnt(s32 arg0);
void Fighter_InitModels(void);

/* JP reads the mode at the end as gBattleSetup[1], from the array base. */
#ifdef VERSION_JP
#define VS_MODE gBattleSetup.unk2
#else
#define VS_MODE gBattleSetup.unk2
#endif

/* US 0x800BEA9C */
void Battle_Init(void) {
    s32 i;

    switch (gBattleSetup.unk2) {
    case 0:
        Snd_PlayXa(0x150000);
        gBattleXaTrack = 0x150000;
        break;
    case 1:
        gBattleXaTrack = gBattleMusic[gBattleCtx[2]][gBattleCtx[3]];
        Snd_PlayXa(gBattleXaTrack);
        break;
    case 2:
    case 3:
        i = rand() & 3;
        gBattleXaTrack = gVersusMusic[i];
        Snd_PlayXa(gBattleXaTrack);
        break;
    }
    Battle_InitCoords();
    Cam_Init();
    Battle_InitLights();
    Battle_InitArenaPolys();
    Fighter_SetAnim(0, 0);
    Fighter_SetAnim(1, 0);
    FntLoad(0x380, 0x100);
    SetDumpFnt(FntOpen(-0x96, -0x44, 0x100, 0xB0, 0, 0x200));
    for (i = 0; i < 5; i++) {
        gModelCoords[i].coord.t[0] = gBattleStartCoords[i].t[0];
        gModelCoords[i].coord.t[1] = gBattleStartCoords[i].t[1];
        gModelCoords[i].coord.t[2] = gBattleStartCoords[i].t[2];
        gModelRots[i].vx = gBattleStartCoords[i].r[0];
        gModelRots[i].vy = gBattleStartCoords[i].r[1];
        gModelRots[i].vz = gBattleStartCoords[i].r[2];
    }
    gBattlePhase = 0x80000002;
    gEvadeState = 0;
    gDemoFrame = 0;
    D_800EDBF0 = 1;
    gAiSettings[0] = gOpponentAiLevels[gBattleCtx[2]][gBattleCtx[3]];
    i = rand() & 0xFF;
    i = i * 5 >> 8;
    gAiSettings[1] = i;
    i = rand() & 0xFF;
    i = i * 5 >> 8;
    gAiSettings[2] = i;
    gBattleOptions[0] = gOptions.unk0[0] & 1;
    gBattleOptions[1] = (gOptions.unk0[0] >> 4) & 1;
    gBattleOptions[2] = gOptions.unk0[1];
    gBattleOptions[3] = gOptions.unk0[2];
    gBattleOptions[4] = gOptions.unk0[3];
    for (i = 0; i < 2; i++) {
        gFighterStats[i].unk0 = RECI(i, gBattleSetup.unk8[i])->unk2;
        gFighterStats[i].unkC = RECI(i, gBattleSetup.unk8[i])->unk3A;
        gFighterStats[i].unk1C = (s16)((s16)RECI(i, gBattleSetup.unk8[i])->unk62 / 5);
        gFighterStats[i].unk24 = RECI(i, gBattleSetup.unk8[i])->unk64;
        gFighterStats[i].unk8 = (s16)((s16)RECI(i, gBattleSetup.unk8[i])->unk46 / 7);
        gFighterStats[i].unk4 = RECI(i, gBattleSetup.unk8[i])->unk60;
        gFighterStats[i].unk2C = RECI(i, gBattleSetup.unk8[i])->unk78;
        gFighterStats[i].unk30 = 100 - RECI(i, gBattleSetup.unk8[i])->unk76;
        gFighterStats[i].unk28 = RECI(i, gBattleSetup.unk8[i])->unk72;
        gFighterStats[i].unk34 = -1;
        gFighterStats[i].unk38 = RECI(i, gBattleSetup.unk8[i])->unk7C;
        if (gFighterStats[i].unk38 >= 10) {
            gFighterStats[i].unk38 -= 10;
        }
        gFighterStats[i].unk3C = RECI(i, gBattleSetup.unk8[i])->unk7E;
        gCommandInput[i][0] = -1;
        gCommandInput[i][1] = -1;
        gVibration[i].unk0 = -1;
        gVibration[i].unk4 = -1;
        gFxSeq[i] = -1;
        gAiMood[i] = -1;
        gFighterStatus[i].unk0 = gFighterStats[i].unkC;
        gFighterStatus[i].unk4 = gFighterStats[i].unk8;
        gFighterStatus[i].unk8 = gFighterStats[i].unk2C;
        gFighterStatus[i].unkC = 0;
        gFighterStatus[i].unk10 = 0;
        gFighterStatus[i].unk14 = 0;
        gFighterStatus[i].unk18 = 0;
        gFighterStatus[i].unk1C = 0;
    }
    gVirtualBattle = 0;
    if (gBattleCtx[2] == 4 && gBattleCtx[3] == 3) {
        gVirtualBattle = 1;
    }
    Fighter_InitModels();
    gBattleTurn = 0;
    gBattleState[2] = 1;
    gBattleState[3] = 0;
    gBattleState[4] = 0;
    gBattleState[15] = 0x10001;
    gBattleState[5] = 0xC80;
    gBattleState[6] = 0xDAC;
    gBattleState[10] = 0xC80;
    gCamMode = 0;
    gBattleState[11] = 0;
    gBattleState[12] = 0;
    gBattleState[13] = 0;
    gBattleState[14] = 0;
    gBattleState[16] = 0;
    gBattleState[17] = 0;
    gBattleState[18] = 0;
    gCamSwing.unk8 = 0xDAC;
    gCamSwing.unkC = 0;
    gCamOrbit.rot.vx = 0;
    gCamOrbit.rot.vy = 0x6E8;
    gCamOrbit.rot.vz = 0;
    gCamOrbit.pos.vx = 0;
    gCamOrbit.pos.vy = 0;
    gCamOrbit.pos.vz = 0;
    gFlashMode = -1;
#ifndef VERSION_JP
    gBattlePausedPhase = -1;
#endif
    D_800EDBF8 = 0;
    gBattleFlags = 0x02000003;
    gBattleState[8] = gCamView.vrx;
    gBattleState[9] = gCamView.vrz;
    if (VS_MODE == 3) {
        gBattleFlags = 0x03000003;
        gBattleOptions[0] = 0;
        gBattleOptions[1] = 0;
        gBattleOptions[2] = VS_MODE;
        gBattleOptions[3] = VS_MODE;
        gBattleOptions[4] = 0;
    }
    if (gBattleOptions[0] == 1) {
        gBattleFlags |= 0x20;
    }
    if (gBattleOptions[1] == 1) {
        gBattleFlags |= 0x40;
    }
    if (gBattleOptions[3] > 0) {
        gBattleFlags |= 8;
    }
    if (gBattleOptions[3] >= 2) {
        gBattleFlags |= 0x10;
    }
    if (gBattleOptions[3] >= 3) {
        gBattleFlags |= 0x2000;
    }
    if (gBattleOptions[4] == 1) {
        gBattleFlags |= 0x800000;
    }
#ifdef VERSION_JP
    if (VS_MODE == 0) {
        gBattleFlags |= 4;
    }
#endif
    gBattleState[0] = 0xE10;
}

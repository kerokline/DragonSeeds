/* The tables of the battle, the camera and the sound, JOB/VS.X:
   US 0x800C790C-0x800C9230, JP 0x800C5A24-0x800C72E8.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_battle.h"
#include "disc_data.h"

/* The camera modes that do not show a fighter: 6 pairs, one word for each
   fighter. */
s32 gCamHideFighterModes[12] DISC_INIT(gCamHideFighterModes, MODEL);
void (*gBattlePhaseFuncs[BATTLE_PHASES])(void)
    DISC_INIT(gBattlePhaseFuncs, FUNCTIONS);
u32 *PS1_FIXED gFighterMotionData[2] DISC_INIT(gFighterMotionData, MEMORY);
s32 gEvadeBits[2] DISC_INIT(gEvadeBits, FLAGS);
u32 *PS1_FIXED gWeaponModelData[4] DISC_INIT(gWeaponModelData, MEMORY);
u32 *PS1_FIXED gReflectorModelData[2] DISC_INIT(gReflectorModelData, MEMORY);
s32 gFighterSoundBanks[10][11] DISC_INIT(gFighterSoundBanks, SOUND);
u8 *gBattleDragonFiles[20][11] DISC_INIT(gBattleDragonFiles, FILES);
u8 *gArenaFiles[4] DISC_INIT(gArenaFiles, FILES);
s32 gCommandButtons[PAD_SETS][8] DISC_INIT(gCommandButtons, INPUT);
s32 gButtonCommands[7] DISC_INIT(gButtonCommands, INPUT);
s32 gPadControlBits[2] DISC_INIT(gPadControlBits, FLAGS);
u8 gAiBehindGaps[8] DISC_INIT(gAiBehindGaps, AI);
u8 gAiLowHpLimits[8] DISC_INIT(gAiLowHpLimits, AI);
u8 gAiAheadGaps[8] DISC_INIT(gAiAheadGaps, AI);
u16 gAiCommandWeights[6][4][3][6] DISC_INIT(gAiCommandWeights, AI);
u16 gAiCounterWeights[3][4][3][6][6] DISC_INIT(gAiCounterWeights, AI);
s32 gAiRangeSteps[7] DISC_INIT(gAiRangeSteps, AI);
u8 gAiCounterChances[8] DISC_INIT(gAiCounterChances, AI);
u8 gAiCounterHpLimits[8] DISC_INIT(gAiCounterHpLimits, AI);
void (*gCommandFuncs[7])(void) DISC_INIT(gCommandFuncs, FUNCTIONS);
s32 gFighterPushSlots[2] DISC_INIT(gFighterPushSlots, ANIMATION);
s32 gFighterStepDistances[2] DISC_INIT(gFighterStepDistances, ANIMATION);
s32 gCriticalBits[2] DISC_INIT(gCriticalBits, FLAGS);
s32 gCommandAnimFrames[7] DISC_INIT(gCommandAnimFrames, ANIMATION);
s32 gCommandDamageFrames[7] DISC_INIT(gCommandDamageFrames, ANIMATION);
s32 gCommandVibrations[7] DISC_INIT(gCommandVibrations, INPUT);
s32 gCommandFxFrames[7] DISC_INIT(gCommandFxFrames, ANIMATION);
s32 gDamageShownBits[2] DISC_INIT(gDamageShownBits, FLAGS);
s32 gHitSounds[2] DISC_INIT(gHitSounds, SOUND);
s32 gHitAnims[2] DISC_INIT(gHitAnims, ANIMATION);
s32 gStrikeAnims[2] DISC_INIT(gStrikeAnims, ANIMATION);
s32 gWaitSounds[2] DISC_INIT(gWaitSounds, SOUND);
u16 gCommandFxSeqs[8] DISC_INIT(gCommandFxSeqs, ANIMATION);
s32 gEvadeStates[4] DISC_INIT(gEvadeStates, MODE);
s32 gEvadeSounds[2] DISC_INIT(gEvadeSounds, SOUND);
u8 gEvadeStartFrames[12] DISC_INIT(gEvadeStartFrames, ANIMATION);
void (*gEvadeFuncs[5])(void) DISC_INIT(gEvadeFuncs, FUNCTIONS);
s32 gEvadeTurns[4] DISC_INIT(gEvadeTurns, ANIMATION);
void (*gBattleEndFuncs[4])(void) DISC_INIT(gBattleEndFuncs, FUNCTIONS);
s32 gDefeatSounds[2] DISC_INIT(gDefeatSounds, SOUND);
s32 gDefeatFxSounds[2] DISC_INIT(gDefeatFxSounds, SOUND);
s32 gVictorySounds[2] DISC_INIT(gVictorySounds, SOUND);
u8 gDefeatFxFrames[10][16] DISC_INIT(gDefeatFxFrames, SOUND);
u8 gDefeatCamModes[10][11] DISC_INIT(gDefeatCamModes, SOUND);
u16 gDefeatCamYaws[2] DISC_INIT(gDefeatCamYaws, ANIMATION);
CoordStart gBattleStartCoords[6] DISC_INIT(gBattleStartCoords, MODEL);
s32 gBattleMusic[5][5] DISC_INIT(gBattleMusic, SOUND);
s32 gVersusMusic[4] DISC_INIT(gVersusMusic, SOUND);
u8 gOpponentAiLevels[5][5] DISC_INIT(gOpponentAiLevels, SOUND);
LightStart gBattleLights[3] DISC_INIT(gBattleLights, MODEL);
s32 gArenaFogColors[4] DISC_INIT(gArenaFogColors, COLOR);
u32 *PS1_FIXED gFighterModelData[2] DISC_INIT(gFighterModelData, MEMORY);
s16 gFormSoundClasses[12] DISC_INIT(gFormSoundClasses, SOUND);
s32 gCamShotPitches[5] DISC_INIT(gCamShotPitches, ANIMATION);
s32 gCamShotYaws[5] DISC_INIT(gCamShotYaws, ANIMATION);
s32 gCamShotHeights[5] DISC_INIT(gCamShotHeights, ANIMATION);
s32 gCamEvadeTargets[2] DISC_INIT(gCamEvadeTargets, ANIMATION);
s32 gCamEvadeOffsets[5] DISC_INIT(gCamEvadeOffsets, ANIMATION);
s32 gCamSwingPitches[4] DISC_INIT(gCamSwingPitches, ANIMATION);
s32 gCamOrbitSteps[2] DISC_INIT(gCamOrbitSteps, ANIMATION);
u32 gAnimRunBits[2] DISC_INIT(gAnimRunBits, FLAGS);
u8 gArenaTopStripUs[2][4] DISC_INIT(gArenaTopStripUs, SPRITE);
void (*gFxSeqFuncs[4])(void) DISC_INIT(gFxSeqFuncs, FUNCTIONS);
s32 gStrikeSounds[7][2] DISC_INIT(gStrikeSounds, SOUND);
s32 gShotSounds[6][3] DISC_INIT(gShotSounds, SOUND);
#ifdef VERSION_JP
/* Not zero on the disc, and US does not have it. */
/* Type not known: no C reads it. */
u8 D_800C72E4_jp[4] DISC_INIT(D_800C72E4_jp, UNKNOWN);
#endif

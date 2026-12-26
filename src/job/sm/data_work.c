/* The work variables of the town, of the shops, of the lab and of the training
   games, JOB/SM.X: .data US 0x8010D0C0-0x8010DFF0, JP 0x800FB8A8-0x800FC7B0.
   The order is not the same on the two discs. The values come from the disc
   (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_work.h"
#include "disc_data.h"

#ifdef VERSION_JP
/* The draw areas of the dragon in the town map, one for each frame buffer. */
Prim0C D_8010D0C0[2] DISC_INIT(D_8010D0C0, STATE);
/* Type not known: no C reads it. */
u8 D_8010D0D8[8] DISC_INIT(D_8010D0D8, UNKNOWN);
/* The draw areas of the full screen, one for each frame buffer. */
Prim0C D_8010D0E0[2] DISC_INIT(D_8010D0E0, STATE);
/* The step of the save screen. */
u8 gSaveSum DISC_INIT(gSaveSum, STATE);
/* Type not known: no C reads it. */
u8 D_800FB8E4_jp[4] DISC_INIT(D_800FB8E4_jp, UNKNOWN);
s32 gSaveMessages[4] DISC_INIT(gSaveMessages, STATE);
s32 gForestWildIds[3] DISC_INIT(gForestWildIds, STATE);
/* Type not known: no C reads it. It is not zero on the disc. */
u8 D_800FB904_jp[4] DISC_INIT(D_800FB904_jp, UNKNOWN);
u8 gWeaponGreetCount DISC_INIT(gWeaponGreetCount, STATE);
s32 gWeaponSlideNeeded DISC_INIT(gWeaponSlideNeeded, STATE);
s16 gWeaponLeaveLine DISC_INIT(gWeaponLeaveLine, STATE);
u8 gWeaponExplainPicked DISC_INIT(gWeaponExplainPicked, STATE);
s16 gWeaponBuyAsk DISC_INIT(gWeaponBuyAsk, STATE);
u8 D_8010D29E DISC_INIT(D_8010D29E, STATE);
GsBOXF gWeaponCursorBox DISC_INIT(gWeaponCursorBox, STATE);
/* The price factor of the weapon shop: it is lower in a sale (WeaponShop_Buy). */
float gWeaponBuyRate DISC_INIT(gWeaponBuyRate, STATE);
u8 gWeaponPaid DISC_INIT(gWeaponPaid, STATE);
/* The same factor for WeaponShop_AskEquip. */
float gWeaponEquipRate DISC_INIT(gWeaponEquipRate, STATE);
s16 gWeaponOldPrice DISC_INIT(gWeaponOldPrice, STATE);
s16 gWeaponOldPriceDigits DISC_INIT(gWeaponOldPriceDigits, STATE);
s16 gWeaponOldPriceRest DISC_INIT(gWeaponOldPriceRest, STATE);
s16 gWeaponHasOld DISC_INIT(gWeaponHasOld, STATE);
u8 gEndingPosterCount DISC_INIT(gEndingPosterCount, STATE);
s16 gShopWeaponExtra[3] DISC_INIT(gShopWeaponExtra, STATE);
s16 gShopReflectorExtra[3] DISC_INIT(gShopReflectorExtra, STATE);
/* Type not known: no C reads it. */
u8 D_800FB950_jp[8] DISC_INIT(D_800FB950_jp, UNKNOWN);
s16 gEndingStripY[16] DISC_INIT(gEndingStripY, STATE);
s16 gEndingStripBright[12] DISC_INIT(gEndingStripBright, STATE);
s32 gEndingScroll DISC_INIT(gEndingScroll, STATE);
s32 gWeaponShopStep DISC_INIT(gWeaponShopStep, STATE);
s16 gEndingPosterZoom DISC_INIT(gEndingPosterZoom, STATE);
/* Type not known: no C reads it. */
u8 D_800FB99C_jp[4] DISC_INIT(D_800FB99C_jp, UNKNOWN);
u8 gJunkShopOpen DISC_INIT(gJunkShopOpen, STATE);
u8 gJunkSecondText DISC_INIT(gJunkSecondText, STATE);
u8 gJunkHostReady DISC_INIT(gJunkHostReady, STATE);
u8 gJunkTitlePictureShown DISC_INIT(gJunkTitlePictureShown, STATE);
u8 gJunkGiftGiven DISC_INIT(gJunkGiftGiven, STATE);
s16 gJunkItemAsk DISC_INIT(gJunkItemAsk, STATE);
s16 gJunkItemSlideDone DISC_INIT(gJunkItemSlideDone, STATE);
u8 gJunkLeavePhase DISC_INIT(gJunkLeavePhase, STATE);
s16 gJunkGearPhase DISC_INIT(gJunkGearPhase, STATE);
s16 gJunkGearSlideDone DISC_INIT(gJunkGearSlideDone, STATE);
u8 gJunkEquipPaid DISC_INIT(gJunkEquipPaid, STATE);
u8 gJunkEquipPhase DISC_INIT(gJunkEquipPhase, STATE);
s16 gJunkOldPrice DISC_INIT(gJunkOldPrice, STATE);
s16 gJunkOldPriceDigits DISC_INIT(gJunkOldPriceDigits, STATE);
s16 gJunkOldPriceRest DISC_INIT(gJunkOldPriceRest, STATE);
s16 gJunkCanEquip DISC_INIT(gJunkCanEquip, STATE);
s16 gJunkHasOld DISC_INIT(gJunkHasOld, STATE);
s16 gJunkTrophyHostReady DISC_INIT(gJunkTrophyHostReady, STATE);
s16 gJunkTrophyAnswered DISC_INIT(gJunkTrophyAnswered, STATE);
s16 gJunkTrophySold DISC_INIT(gJunkTrophySold, STATE);
u8 gJunkTrophyRefusals DISC_INIT(gJunkTrophyRefusals, STATE);
/* Type not known: no C reads it. */
u8 D_800FB9C4_jp[4] DISC_INIT(D_800FB9C4_jp, UNKNOWN);
s32 gJunkDayItems[2] DISC_INIT(gJunkDayItems, STATE);
s16 gJunkItemCursor DISC_INIT(gJunkItemCursor, STATE);
s32 gJunkShopStep DISC_INIT(gJunkShopStep, STATE);
u8 gReceptionVisited DISC_INIT(gReceptionVisited, STATE);
u8 gReceptionRoom DISC_INIT(gReceptionRoom, STATE);
s16 gBreedMenuLeaving DISC_INIT(gBreedMenuLeaving, STATE);
u8 D_8010D38E DISC_INIT(D_8010D38E, STATE);
u8 gBreedCombineFrames DISC_INIT(gBreedCombineFrames, STATE);
u16 gBreedChosenPhrase DISC_INIT(gBreedChosenPhrase, STATE);
s32 gBreedConfirmOpen DISC_INIT(gBreedConfirmOpen, STATE);
u8 gBreedNameDone DISC_INIT(gBreedNameDone, STATE);
GsSPRITE gBreedNamePanel DISC_INIT(gBreedNamePanel, STATE);
s32 gBreedNamePhase DISC_INIT(gBreedNamePhase, STATE);
u8 gBiobankGreetDone DISC_INIT(gBiobankGreetDone, STATE);
s16 gBiobankMenuLeaving DISC_INIT(gBiobankMenuLeaving, STATE);
u8 gBiobankCursor DISC_INIT(gBiobankCursor, STATE);
u8 gBiobankAction DISC_INIT(gBiobankAction, STATE);
u8 gRemakePhase DISC_INIT(gRemakePhase, STATE);
u8 gRemakeFrames DISC_INIT(gRemakeFrames, STATE);
u8 gRemakeResult DISC_INIT(gRemakeResult, STATE);
u8 gBiobankCellsReady DISC_INIT(gBiobankCellsReady, STATE);
s16 gNurseryDragonReady DISC_INIT(gNurseryDragonReady, STATE);
s16 gNurseryMenuLeaving DISC_INIT(gNurseryMenuLeaving, STATE);
/* Type not known: no C reads it. */
u8 D_800FBA20_jp[8] DISC_INIT(D_800FBA20_jp, UNKNOWN);
POLY_FT4 gNurseryShowPoly DISC_INIT(gNurseryShowPoly, STATE);
u8 gNurseryShowLeaving DISC_INIT(gNurseryShowLeaving, STATE);
u8 gNurseryShowDrawn DISC_INIT(gNurseryShowDrawn, STATE);
s16 gNurseryMakeTalk DISC_INIT(gNurseryMakeTalk, STATE);
s16 gNurseryMakePhase DISC_INIT(gNurseryMakePhase, STATE);
u8 gTankScrollStep DISC_INIT(gTankScrollStep, STATE);
s16 gTankBubbleX[184] DISC_INIT(gTankBubbleX, STATE);
s16 gTankBubbleY[184] DISC_INIT(gTankBubbleY, STATE);
s16 gTankBubbleSpeed[180] DISC_INIT(gTankBubbleSpeed, STATE);
s16 gTankBobOffset[4] DISC_INIT(gTankBobOffset, STATE);
s16 gTankBobDir[4] DISC_INIT(gTankBobDir, STATE);
s16 gTankPictures[4] DISC_INIT(gTankPictures, STATE);
GsSPRITE gTankSprite DISC_INIT(gTankSprite, STATE);
/* Type not known: no C reads it. */
u8 D_800FBEDC_jp[0xC] DISC_INIT(D_800FBEDC_jp, UNKNOWN);
GsSPRITE gTankBaseSprite DISC_INIT(gTankBaseSprite, STATE);
/* Type not known: no C reads it. */
u8 D_800FBF0C_jp[0xC] DISC_INIT(D_800FBF0C_jp, UNKNOWN);
GsSPRITE gTankCreatureSprites[4] DISC_INIT(gTankCreatureSprites, STATE);
GsBOXF gTankBubbleBox DISC_INIT(gTankBubbleBox, STATE);
s16 gRemakeGlyphs[120] DISC_INIT(gRemakeGlyphs, STATE);
s16 gRemakeGlyphCount DISC_INIT(gRemakeGlyphCount, STATE);
/* Type not known: no C reads it. */
u8 D_800FC0AC_jp[0xC] DISC_INIT(D_800FC0AC_jp, UNKNOWN);
s16 gRemakeLineStarts[10] DISC_INIT(gRemakeLineStarts, STATE);
s16 gRemakeTextFrames DISC_INIT(gRemakeTextFrames, STATE);
s32 gFaceFrames DISC_INIT(gFaceFrames, STATE);
s32 gFaceBlinkFrame DISC_INIT(gFaceBlinkFrame, STATE);
s32 gFaceMouthFrame DISC_INIT(gFaceMouthFrame, STATE);
u16 gFaceMouth DISC_INIT(gFaceMouth, STATE);
u16 gFaceSilent DISC_INIT(gFaceSilent, STATE);
u8 gLabSlideFrame DISC_INIT(gLabSlideFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800FC0E1_jp DISC_INIT(D_800FC0E1_jp, UNKNOWN);
/* The first of the two boosts: gNurseryBoosts below. */
u8 gNurseryBoost1 DISC_INIT(gNurseryBoost1, STATE);
u8 gNurseryBoost2 DISC_INIT(gNurseryBoost2, STATE);
s32 gLabRoom DISC_INIT(gLabRoom, STATE);
s32 gReceptionStep DISC_INIT(gReceptionStep, STATE);
s32 gBreedStep DISC_INIT(gBreedStep, STATE);
s32 gBiobankStep DISC_INIT(gBiobankStep, STATE);
s32 gNurseryStep DISC_INIT(gNurseryStep, STATE);
GsSPRITE gMuscleCoverSprites[2] DISC_INIT(gMuscleCoverSprites, STATE);
/* The function of the scene (Sm_Main). */
void (*gSmSceneFunc)(void) DISC_INIT(gSmSceneFunc, STATE);
s32 gSaveRetried DISC_INIT(gSaveRetried, STATE);
u8 gShopSlideFrame DISC_INIT(gShopSlideFrame, STATE);
/* Type not known: no C reads it. */
u8 D_800FC14C_jp[4] DISC_INIT(D_800FC14C_jp, UNKNOWN);
DlgState gDlgTextState DISC_INIT(gDlgTextState, STATE);
s32 D_8010D150 DISC_INIT(D_8010D150, STATE);
/* Type not known: no C reads it. */
u8 D_800FC17C_jp[4] DISC_INIT(D_800FC17C_jp, UNKNOWN);
GsSPRITE D_8010DBC0[4] DISC_INIT(D_8010DBC0, STATE);
s32 gTownMapStep DISC_INIT(gTownMapStep, STATE);
/* Type not known: no C reads it. */
u8 D_800FC214_jp[4] DISC_INIT(D_800FC214_jp, UNKNOWN);
s32 gNameEntryState[4] DISC_INIT(gNameEntryState, STATE);
u8 gShopGearIndex DISC_INIT(gShopGearIndex, STATE);
/* Type not known: no C reads it. */
u8 D_800FC22C_jp[4] DISC_INIT(D_800FC22C_jp, UNKNOWN);
POLY_G4 gShopDlgWindow DISC_INIT(gShopDlgWindow, STATE);
/* Type not known: no C reads it. */
u8 D_800FC254_jp[4] DISC_INIT(D_800FC254_jp, UNKNOWN);
GsSPRITE D_8010DC50[3] DISC_INIT(D_8010DC50, STATE);
/* Type not known: no C reads it. */
u8 D_800FC2C4_jp[4] DISC_INIT(D_800FC2C4_jp, UNKNOWN);
GsSPRITE gShopPictureSprite DISC_INIT(gShopPictureSprite, STATE);
s32 gSavePort DISC_INIT(gSavePort, STATE);
GsSPRITE gMuscleFlameSprites[3] DISC_INIT(gMuscleFlameSprites, STATE);
s32 D_8010D174 DISC_INIT(D_8010D174, STATE);
/* Type not known: no C reads it. */
u8 D_800FC360_jp[8] DISC_INIT(D_800FC360_jp, UNKNOWN);
GsSPRITE gMiniGameScoreSprites[3] DISC_INIT(gMiniGameScoreSprites, STATE);
s32 gSaveStep DISC_INIT(gSaveStep, STATE);
s32 gSaveCardDone DISC_INIT(gSaveCardDone, STATE);
s32 D_8010D188 DISC_INIT(D_8010D188, STATE);
s32 D_8010D190[2] DISC_INIT(D_8010D190, STATE);
u8 gShopStockList DISC_INIT(gShopStockList, STATE);
/* Type not known: no C reads it. */
u8 D_800FC3EC_jp[4] DISC_INIT(D_800FC3EC_jp, UNKNOWN);
s32 gNameEntrySums[2] DISC_INIT(gNameEntrySums, STATE);
NameString gNameEntryString DISC_INIT(gNameEntryString, STATE);
/* Type not known: no C reads it. */
u8 D_800FC40C_jp[4] DISC_INIT(D_800FC40C_jp, UNKNOWN);
s16 gNameEntryText[BY_DISC(16, 8)] DISC_INIT(gNameEntryText, STATE);
GsSPRITE D_8010DDA0 DISC_INIT(D_8010DDA0, STATE);
/* Type not known: no C reads it. */
u8 D_800FC444_jp[4] DISC_INIT(D_800FC444_jp, UNKNOWN);
GsBOXF gPanelBox DISC_INIT(gPanelBox, STATE);
/* The text of the dialogue window. */
void *gDlgText DISC_INIT(gDlgText, STATE);
u8 gShopMenuFrames DISC_INIT(gShopMenuFrames, STATE);
s32 gForestWildCursor[4] DISC_INIT(gForestWildCursor, STATE);
s32 gSaveNeedsName DISC_INIT(gSaveNeedsName, STATE);
/* Type not known: no C reads it. */
u8 D_800FC474_jp[4] DISC_INIT(D_800FC474_jp, UNKNOWN);
GsSPRITE D_8010DAF8 DISC_INIT(D_8010DAF8, STATE);
/* Type not known: no C reads it. */
u8 D_800FC49C_jp[4] DISC_INIT(D_800FC49C_jp, UNKNOWN);
GsSPRITE gDlgNextIconSprite DISC_INIT(gDlgNextIconSprite, STATE);
/* Type not known: no C reads it. */
u8 D_800FC4C4_jp[4] DISC_INIT(D_800FC4C4_jp, UNKNOWN);
GsSPRITE gMiniGameRoundSprite DISC_INIT(gMiniGameRoundSprite, STATE);
/* Type not known: no C reads it. */
u8 D_800FC4EC_jp[4] DISC_INIT(D_800FC4EC_jp, UNKNOWN);
s32 gSceneState[12] DISC_INIT(gSceneState, STATE);
GsSPRITE D_8010DDF0 DISC_INIT(D_8010DDF0, STATE);
/* Type not known: no C reads it. */
u8 D_800FC544_jp[4] DISC_INIT(D_800FC544_jp, UNKNOWN);
GsSPRITE gMiniGameButtonIcons[2] DISC_INIT(gMiniGameButtonIcons, STATE);
s32 gShopFrameCount DISC_INIT(gShopFrameCount, STATE);
s32 D_8010D228 DISC_INIT(D_8010D228, STATE);
GsSPRITE D_8010DE60[2] DISC_INIT(D_8010DE60, STATE);
/* The work of the scene: each scene has its own use. */
s32 D_8010D230[16] DISC_INIT(D_8010D230, STATE);
GsSPRITE D_8010DEA8[2] DISC_INIT(D_8010DEA8, STATE);
POLY_G4 gMiniGameTextBox DISC_INIT(gMiniGameTextBox, STATE);
/* Type not known: no C reads it. */
u8 D_800FC68C_jp[4] DISC_INIT(D_800FC68C_jp, UNKNOWN);
GsSPRITE D_8010DB48 DISC_INIT(D_8010DB48, STATE);
/* Type not known: no C reads it. */
u8 D_800FC6B4_jp[4] DISC_INIT(D_800FC6B4_jp, UNKNOWN);
GsSPRITE D_8010DF18[2] DISC_INIT(D_8010DF18, STATE);
GsSPRITE gMiniGameBackSprites[2] DISC_INIT(gMiniGameBackSprites, STATE);
s32 gTournamentEntry DISC_INIT(gTournamentEntry, STATE);
/* Type not known: no C reads it. */
u8 D_800FC74C_jp[4] DISC_INIT(D_800FC74C_jp, UNKNOWN);
s32 gSaveListCursor[2] DISC_INIT(gSaveListCursor, STATE);
s32 gSaveFileIndex DISC_INIT(gSaveFileIndex, STATE);
s32 gSaveFileCount DISC_INIT(gSaveFileCount, STATE);
GsSPRITE gMuscleTargetSprites[2] DISC_INIT(gMuscleTargetSprites, STATE);
s32 D_8010D288[2] DISC_INIT(D_8010D288, STATE);
#else
/* The draw areas of the dragon in the town map, one for each frame buffer. */
Prim0C D_8010D0C0[2] DISC_INIT(D_8010D0C0, STATE);
/* Type not known: no C reads it. */
u8 D_8010D0D8[8] DISC_INIT(D_8010D0D8, UNKNOWN);
/* The draw areas of the full screen, one for each frame buffer. */
Prim0C D_8010D0E0[2] DISC_INIT(D_8010D0E0, STATE);
/* The step of the save screen. */
u8 gSaveSum DISC_INIT(gSaveSum, STATE);
/* Type not known: no C reads it. */
u8 D_8010D0FC[4] DISC_INIT(D_8010D0FC, UNKNOWN);
s32 gSaveMessages[4] DISC_INIT(gSaveMessages, STATE);
s32 gForestWildIds[3] DISC_INIT(gForestWildIds, STATE);
/* The function of the scene (Sm_Main). */
void (*gSmSceneFunc)(void) DISC_INIT(gSmSceneFunc, STATE);
s32 gSaveRetried DISC_INIT(gSaveRetried, STATE);
/* Type not known: no C reads it. */
u8 D_8010D124[4] DISC_INIT(D_8010D124, UNKNOWN);
DlgState gDlgTextState DISC_INIT(gDlgTextState, STATE);
s32 D_8010D150 DISC_INIT(D_8010D150, STATE);
/* Type not known: no C reads it. */
u8 D_8010D154[4] DISC_INIT(D_8010D154, UNKNOWN);
s32 gTownMapStep DISC_INIT(gTownMapStep, STATE);
/* Type not known: no C reads it. */
u8 D_8010D15C[4] DISC_INIT(D_8010D15C, UNKNOWN);
s32 gNameEntryState[4] DISC_INIT(gNameEntryState, STATE);
s32 gSavePort DISC_INIT(gSavePort, STATE);
s32 D_8010D174 DISC_INIT(D_8010D174, STATE);
/* Type not known: no C reads it. */
u8 D_8010D178[8] DISC_INIT(D_8010D178, UNKNOWN);
s32 gSaveStep DISC_INIT(gSaveStep, STATE);
s32 gSaveCardDone DISC_INIT(gSaveCardDone, STATE);
s32 D_8010D188 DISC_INIT(D_8010D188, STATE);
/* Type not known: no C reads it. */
u8 D_8010D18C[4] DISC_INIT(D_8010D18C, UNKNOWN);
s32 D_8010D190[2] DISC_INIT(D_8010D190, STATE);
s32 gNameEntrySums[2] DISC_INIT(gNameEntrySums, STATE);
NameString gNameEntryString DISC_INIT(gNameEntryString, STATE);
s16 gNameEntryText[BY_DISC(16, 8)] DISC_INIT(gNameEntryText, STATE);
s32 gForestWildCursor[4] DISC_INIT(gForestWildCursor, STATE);
s32 gSaveNeedsName DISC_INIT(gSaveNeedsName, STATE);
/* Type not known: no C reads it. */
u8 D_8010D1F4[4] DISC_INIT(D_8010D1F4, UNKNOWN);
s32 gSceneState[12] DISC_INIT(gSceneState, STATE);
s32 D_8010D228 DISC_INIT(D_8010D228, STATE);
/* Type not known: no C reads it. */
u8 D_8010D22C[4] DISC_INIT(D_8010D22C, UNKNOWN);
/* The work of the scene: each scene has its own use. */
s32 D_8010D230[16] DISC_INIT(D_8010D230, STATE);
s32 gTournamentEntry DISC_INIT(gTournamentEntry, STATE);
/* Type not known: no C reads it. */
u8 D_8010D274[4] DISC_INIT(D_8010D274, UNKNOWN);
s32 gSaveListCursor[2] DISC_INIT(gSaveListCursor, STATE);
s32 gSaveFileIndex DISC_INIT(gSaveFileIndex, STATE);
s32 gSaveFileCount DISC_INIT(gSaveFileCount, STATE);
s32 D_8010D288[2] DISC_INIT(D_8010D288, STATE);
u8 gWeaponPausedStep DISC_INIT(gWeaponPausedStep, STATE);
u8 gWeaponPausedFrame DISC_INIT(gWeaponPausedFrame, STATE);
u8 gWeaponGreetCount DISC_INIT(gWeaponGreetCount, STATE);
s32 gWeaponSlideNeeded DISC_INIT(gWeaponSlideNeeded, STATE);
s16 gWeaponLeaveLine DISC_INIT(gWeaponLeaveLine, STATE);
u8 gWeaponExplainPicked DISC_INIT(gWeaponExplainPicked, STATE);
s16 gWeaponBuyAsk DISC_INIT(gWeaponBuyAsk, STATE);
u8 D_8010D29E DISC_INIT(D_8010D29E, STATE);
GsBOXF gWeaponCursorBox DISC_INIT(gWeaponCursorBox, STATE);
/* The price factor of the weapon shop: it is lower in a sale (WeaponShop_Buy). */
float gWeaponBuyRate DISC_INIT(gWeaponBuyRate, STATE);
u8 gWeaponPaid DISC_INIT(gWeaponPaid, STATE);
/* The same factor for WeaponShop_AskEquip. */
float gWeaponEquipRate DISC_INIT(gWeaponEquipRate, STATE);
s16 gWeaponOldPrice DISC_INIT(gWeaponOldPrice, STATE);
s16 gWeaponOldPriceDigits DISC_INIT(gWeaponOldPriceDigits, STATE);
s16 gWeaponOldPriceRest DISC_INIT(gWeaponOldPriceRest, STATE);
s16 gWeaponHasOld DISC_INIT(gWeaponHasOld, STATE);
u8 gEndingPosterCount DISC_INIT(gEndingPosterCount, STATE);
u8 gEndingSkip DISC_INIT(gEndingSkip, STATE);
s16 gShopWeaponExtra[3] DISC_INIT(gShopWeaponExtra, STATE);
s16 gShopReflectorExtra[3] DISC_INIT(gShopReflectorExtra, STATE);
/* Type not known: no C reads it. */
u8 D_8010D2D8[8] DISC_INIT(D_8010D2D8, UNKNOWN);
s16 gEndingStripY[16] DISC_INIT(gEndingStripY, STATE);
s16 gEndingStripBright[12] DISC_INIT(gEndingStripBright, STATE);
s32 gEndingScroll DISC_INIT(gEndingScroll, STATE);
s32 gWeaponShopStep DISC_INIT(gWeaponShopStep, STATE);
s16 gEndingPosterZoom DISC_INIT(gEndingPosterZoom, STATE);
u8 gShopSlideFrame DISC_INIT(gShopSlideFrame, STATE);
u8 gShopGearIndex DISC_INIT(gShopGearIndex, STATE);
/* Type not known: no C reads it. */
u8 D_8010D324[4] DISC_INIT(D_8010D324, UNKNOWN);
GsSPRITE gShopPictureSprite DISC_INIT(gShopPictureSprite, STATE);
u8 gShopStockList DISC_INIT(gShopStockList, STATE);
u8 gJunkPausedStep DISC_ALIGNED DISC_INIT(gJunkPausedStep, STATE);
u8 gJunkPausedFrame DISC_INIT(gJunkPausedFrame, STATE);
u8 gJunkShopOpen DISC_INIT(gJunkShopOpen, STATE);
u8 gJunkSecondText DISC_INIT(gJunkSecondText, STATE);
u8 gJunkHostReady DISC_INIT(gJunkHostReady, STATE);
u8 gJunkTitlePictureShown DISC_INIT(gJunkTitlePictureShown, STATE);
u8 gJunkGiftGiven DISC_INIT(gJunkGiftGiven, STATE);
s16 gJunkItemAsk DISC_INIT(gJunkItemAsk, STATE);
s16 gJunkItemSlideDone DISC_INIT(gJunkItemSlideDone, STATE);
u8 gJunkLeavePhase DISC_INIT(gJunkLeavePhase, STATE);
s16 gJunkGearPhase DISC_INIT(gJunkGearPhase, STATE);
s16 gJunkGearSlideDone DISC_INIT(gJunkGearSlideDone, STATE);
u8 gJunkEquipPaid DISC_INIT(gJunkEquipPaid, STATE);
u8 gJunkEquipPhase DISC_INIT(gJunkEquipPhase, STATE);
s16 gJunkOldPrice DISC_INIT(gJunkOldPrice, STATE);
s16 gJunkOldPriceDigits DISC_INIT(gJunkOldPriceDigits, STATE);
s16 gJunkOldPriceRest DISC_INIT(gJunkOldPriceRest, STATE);
s16 gJunkCanEquip DISC_INIT(gJunkCanEquip, STATE);
s16 gJunkHasOld DISC_INIT(gJunkHasOld, STATE);
s16 gJunkTrophyHostReady DISC_INIT(gJunkTrophyHostReady, STATE);
s16 gJunkTrophyAnswered DISC_INIT(gJunkTrophyAnswered, STATE);
s16 gJunkTrophySold DISC_INIT(gJunkTrophySold, STATE);
u8 gJunkTrophyRefusals DISC_INIT(gJunkTrophyRefusals, STATE);
s32 gJunkDayItems[2] DISC_INIT(gJunkDayItems, STATE);
s16 gJunkItemCursor DISC_INIT(gJunkItemCursor, STATE);
s32 gJunkShopStep DISC_INIT(gJunkShopStep, STATE);
u8 gLabPausedStep DISC_INIT(gLabPausedStep, STATE);
u8 gLabPausedFrame DISC_INIT(gLabPausedFrame, STATE);
u8 gReceptionVisited DISC_INIT(gReceptionVisited, STATE);
u8 gReceptionRoom DISC_INIT(gReceptionRoom, STATE);
s16 gBreedMenuLeaving DISC_INIT(gBreedMenuLeaving, STATE);
u8 D_8010D38E DISC_INIT(D_8010D38E, STATE);
u8 gBreedCombineFrames DISC_INIT(gBreedCombineFrames, STATE);
u16 gBreedChosenPhrase DISC_INIT(gBreedChosenPhrase, STATE);
s32 gBreedConfirmOpen DISC_INIT(gBreedConfirmOpen, STATE);
u8 gBreedNameDone DISC_INIT(gBreedNameDone, STATE);
/* Type not known: no C reads it. */
u8 D_8010D39C[0xC] DISC_INIT(D_8010D39C, UNKNOWN);
GsSPRITE gBreedNamePanel DISC_INIT(gBreedNamePanel, STATE);
s32 gBreedNamePhase DISC_INIT(gBreedNamePhase, STATE);
u8 gBiobankGreetDone DISC_INIT(gBiobankGreetDone, STATE);
s16 gBiobankMenuLeaving DISC_INIT(gBiobankMenuLeaving, STATE);
u8 gBiobankCursor DISC_INIT(gBiobankCursor, STATE);
u8 gBiobankAction DISC_INIT(gBiobankAction, STATE);
u8 gRemakePhase DISC_INIT(gRemakePhase, STATE);
u8 gRemakeFrames DISC_INIT(gRemakeFrames, STATE);
u8 gRemakeResult DISC_INIT(gRemakeResult, STATE);
u8 gBiobankCellsReady DISC_INIT(gBiobankCellsReady, STATE);
u8 gBiobankHelpPage DISC_INIT(gBiobankHelpPage, STATE);
u8 gBiobankHelpFrames DISC_INIT(gBiobankHelpFrames, STATE);
s16 gNurseryDragonReady DISC_INIT(gNurseryDragonReady, STATE);
s16 gNurseryMenuLeaving DISC_INIT(gNurseryMenuLeaving, STATE);
/* Type not known: no C reads it. */
u8 D_8010D3E0[8] DISC_INIT(D_8010D3E0, UNKNOWN);
POLY_FT4 gNurseryShowPoly DISC_INIT(gNurseryShowPoly, STATE);
u8 gNurseryShowLeaving DISC_INIT(gNurseryShowLeaving, STATE);
u8 gNurseryShowDrawn DISC_INIT(gNurseryShowDrawn, STATE);
s16 gNurseryMakeTalk DISC_INIT(gNurseryMakeTalk, STATE);
s16 gNurseryMakePhase DISC_INIT(gNurseryMakePhase, STATE);
u8 gNurseryBoostPage DISC_INIT(gNurseryBoostPage, STATE);
u8 gTankScrollStep DISC_INIT(gTankScrollStep, STATE);
s16 gTankBubbleX[184] DISC_INIT(gTankBubbleX, STATE);
s16 gTankBubbleY[184] DISC_INIT(gTankBubbleY, STATE);
s16 gTankBubbleSpeed[180] DISC_INIT(gTankBubbleSpeed, STATE);
s16 gTankBobOffset[4] DISC_INIT(gTankBobOffset, STATE);
s16 gTankBobDir[4] DISC_INIT(gTankBobDir, STATE);
s16 gTankPictures[4] DISC_INIT(gTankPictures, STATE);
GsSPRITE gTankSprite DISC_INIT(gTankSprite, STATE);
/* Type not known: no C reads it. */
u8 D_8010D89C[0xC] DISC_INIT(D_8010D89C, UNKNOWN);
GsSPRITE gTankBaseSprite DISC_INIT(gTankBaseSprite, STATE);
/* Type not known: no C reads it. */
u8 D_8010D8CC[0xC] DISC_INIT(D_8010D8CC, UNKNOWN);
GsSPRITE gTankCreatureSprites[4] DISC_INIT(gTankCreatureSprites, STATE);
GsBOXF gTankBubbleBox DISC_INIT(gTankBubbleBox, STATE);
s16 gRemakeGlyphs[120] DISC_INIT(gRemakeGlyphs, STATE);
s16 gRemakeGlyphCount DISC_INIT(gRemakeGlyphCount, STATE);
/* Type not known: no C reads it. */
u8 D_8010DA6C[0xC] DISC_INIT(D_8010DA6C, UNKNOWN);
s16 gRemakeLineStarts[10] DISC_INIT(gRemakeLineStarts, STATE);
s16 gRemakeTextFrames DISC_INIT(gRemakeTextFrames, STATE);
s32 gFaceFrames DISC_INIT(gFaceFrames, STATE);
s32 gFaceBlinkFrame DISC_INIT(gFaceBlinkFrame, STATE);
s32 gFaceMouthFrame DISC_INIT(gFaceMouthFrame, STATE);
u16 gFaceMouth DISC_INIT(gFaceMouth, STATE);
u16 gFaceSilent DISC_INIT(gFaceSilent, STATE);
u8 gLabSlideFrame DISC_INIT(gLabSlideFrame, STATE);
/* Type not known: no C reads it. */
u8 D_8010DAA1 DISC_INIT(D_8010DAA1, UNKNOWN);
/* The first of the two boosts: gNurseryBoosts below. */
u8 gNurseryBoost1 DISC_INIT(gNurseryBoost1, STATE);
u8 gNurseryBoost2 DISC_INIT(gNurseryBoost2, STATE);
s32 gLabRoom DISC_INIT(gLabRoom, STATE);
s32 gReceptionStep DISC_INIT(gReceptionStep, STATE);
s32 gBreedStep DISC_INIT(gBreedStep, STATE);
s32 gBiobankStep DISC_INIT(gBiobankStep, STATE);
s32 gNurseryStep DISC_INIT(gNurseryStep, STATE);
POLY_G4 gShopDlgWindow DISC_INIT(gShopDlgWindow, STATE);
/* Type not known: no C reads it. */
u8 D_8010DADC[4] DISC_INIT(D_8010DADC, UNKNOWN);
GsBOXF gPanelBox DISC_INIT(gPanelBox, STATE);
/* The text of the dialogue window. */
void *gDlgText DISC_INIT(gDlgText, STATE);
u8 gShopMenuFrames DISC_INIT(gShopMenuFrames, STATE);
GsSPRITE D_8010DAF8 DISC_INIT(D_8010DAF8, STATE);
/* Type not known: no C reads it. */
u8 D_8010DB1C[4] DISC_INIT(D_8010DB1C, UNKNOWN);
GsSPRITE gDlgNextIconSprite DISC_INIT(gDlgNextIconSprite, STATE);
s32 gShopFrameCount DISC_INIT(gShopFrameCount, STATE);
GsSPRITE D_8010DB48 DISC_INIT(D_8010DB48, STATE);
/* Type not known: no C reads it. */
u8 D_8010DB6C[4] DISC_INIT(D_8010DB6C, UNKNOWN);
u8 gMuscleTextPage DISC_INIT(gMuscleTextPage, STATE);
/* Type not known: no C reads it. */
u8 D_8010DB74[4] DISC_INIT(D_8010DB74, UNKNOWN);
GsSPRITE gMuscleCoverSprites[2] DISC_INIT(gMuscleCoverSprites, STATE);
GsSPRITE D_8010DBC0[4] DISC_INIT(D_8010DBC0, STATE);
GsSPRITE D_8010DC50[3] DISC_INIT(D_8010DC50, STATE);
/* Type not known: no C reads it. */
u8 D_8010DCBC[4] DISC_INIT(D_8010DCBC, UNKNOWN);
GsSPRITE gMuscleFlameSprites[3] DISC_INIT(gMuscleFlameSprites, STATE);
/* Type not known: no C reads it. */
u8 D_8010DD2C[4] DISC_INIT(D_8010DD2C, UNKNOWN);
GsSPRITE gMiniGameScoreSprites[3] DISC_INIT(gMiniGameScoreSprites, STATE);
/* Type not known: no C reads it. */
u8 D_8010DD9C[4] DISC_INIT(D_8010DD9C, UNKNOWN);
GsSPRITE D_8010DDA0 DISC_INIT(D_8010DDA0, STATE);
/* Type not known: no C reads it. */
u8 D_8010DDC4[4] DISC_INIT(D_8010DDC4, UNKNOWN);
GsSPRITE gMiniGameRoundSprite DISC_INIT(gMiniGameRoundSprite, STATE);
/* Type not known: no C reads it. */
u8 D_8010DDEC[4] DISC_INIT(D_8010DDEC, UNKNOWN);
GsSPRITE D_8010DDF0 DISC_INIT(D_8010DDF0, STATE);
/* Type not known: no C reads it. */
u8 D_8010DE14[4] DISC_INIT(D_8010DE14, UNKNOWN);
GsSPRITE gMiniGameButtonIcons[2] DISC_INIT(gMiniGameButtonIcons, STATE);
GsSPRITE D_8010DE60[2] DISC_INIT(D_8010DE60, STATE);
GsSPRITE D_8010DEA8[2] DISC_INIT(D_8010DEA8, STATE);
POLY_G4 gMiniGameTextBox DISC_INIT(gMiniGameTextBox, STATE);
/* Type not known: no C reads it. */
u8 D_8010DF14[4] DISC_INIT(D_8010DF14, UNKNOWN);
GsSPRITE D_8010DF18[2] DISC_INIT(D_8010DF18, STATE);
GsSPRITE gMiniGameBackSprites[2] DISC_INIT(gMiniGameBackSprites, STATE);
GsSPRITE gMuscleTargetSprites[2] DISC_INIT(gMuscleTargetSprites, STATE);
#endif

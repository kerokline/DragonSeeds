/* The data of JOB/VM.X: US 0x800A86FC-0x800AB31C, JP 0x800A6AC0-0x800A8BD4, and
   the file name at the start of the image. The strings of the card panels are
   in data_load.c and data_save.c, because C jump tables are between them. The
   values come from the disc (docs/native-data.md). The order of the objects is
   their order in the image. */
#include "vm.h"

#define DISC_DATA "job/vm/data.h"
#include "disc_data.h"

DISC_CONST u8 D_8009D718[10] DISC_INIT(D_8009D718, FILES);
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
GlyphS gSpeciesNames[30][SPECIES_NAME_LEN] DISC_INIT(gSpeciesNames, NAMES);
IconTim gSaveIcons[3] DISC_INIT(gSaveIcons, SPRITE);
DigitUv gDigitUv[10] DISC_INIT(gDigitUv, SPRITE);
#ifdef VERSION_JP
GlyphS gMonthNames[4] DISC_INIT(gMonthNames, NAMES);
#else
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
#endif
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
#ifndef VERSION_JP
NamePlace gSpeciesNamePlaces[30] DISC_INIT(gSpeciesNamePlaces, LAYOUT);
#endif
void (*gDuelSteps[5])(void) DISC_INIT(gDuelSteps, FUNCTIONS);
s16 gCardWaitPictures[2][4] DISC_INIT(gCardWaitPictures, SPRITE);
MenuButton gMenuButtons[10] DISC_INIT(gMenuButtons, LAYOUT);
Rect16 gPictureRects[7] DISC_INIT(gPictureRects, SPRITE);
GlyphS gCardLoadHeadText[3][HEAD_LEN] DISC_INIT(gCardLoadHeadText, TEXT);
GlyphS gCardKeepHeadText[3][HEAD_LEN] DISC_INIT(gCardKeepHeadText, TEXT);
GlyphS gCardSlotLabel[4] DISC_INIT(gCardSlotLabel, TEXT);
GlyphS gCardSaveHeadText[3][HEAD_LEN] DISC_INIT(gCardSaveHeadText, TEXT);
GlyphS gCardNoDataText[2][PANEL_LEN] DISC_INIT(gCardNoDataText, TEXT);
GlyphS gCardNoDragonText[2][PANEL_LEN] DISC_INIT(gCardNoDragonText, TEXT);
GlyphS gCardLoadFailedText[2][PANEL_LEN] DISC_INIT(gCardLoadFailedText, TEXT);
GlyphS gCardLoadDoneText[2][PANEL_LEN] DISC_INIT(gCardLoadDoneText, TEXT);
GlyphS gCardLoadAskText[4][PANEL_LEN] DISC_INIT(gCardLoadAskText, TEXT);
GlyphS gCardInsertText[2][PANEL_SHORT_LEN] DISC_INIT(gCardInsertText, TEXT);
GlyphS gCardCheckText[2][PANEL_SHORT_LEN] DISC_INIT(gCardCheckText, TEXT);
GlyphS gCardLoadingText[2][PANEL_SHORT_LEN] DISC_INIT(gCardLoadingText, TEXT);
GlyphS gCardSelectText[2][PANEL_LEN] DISC_INIT(gCardSelectText, TEXT);
GlyphS gCardNoWagerText[CARD_POOR_ROWS][PANEL_LEN] DISC_INIT(gCardNoWagerText, TEXT);
GlyphS gCardWaitText[2][PANEL_SHORT_LEN] DISC_INIT(gCardWaitText, TEXT);
GlyphS gCardMissingText[4][PANEL_LEN] DISC_INIT(gCardMissingText, TEXT);
GlyphS gCardRemovedText[2][PANEL_LEN] DISC_INIT(gCardRemovedText, TEXT);
GlyphS gDuelWagerHeadText[2][HEAD_WAGER_LEN] DISC_INIT(gDuelWagerHeadText, TEXT);
GlyphS gDuelEmptySlotText[WAGER_EMPTY_LEN] DISC_INIT(gDuelEmptySlotText, TEXT);
GlyphS gDuelNoGearText[WAGER_EMPTY_LEN] DISC_INIT(gDuelNoGearText, TEXT);
GlyphS gDuelCocoonText[WAGER_EMPTY_LEN] DISC_INIT(gDuelCocoonText, TEXT);
GlyphS gDuelLabels[5][WAGER_LABEL_LEN] DISC_INIT(gDuelLabels, TEXT);
s16 gDuelLabelX[5] DISC_INIT(gDuelLabelX, LAYOUT);
GlyphS gGearGroupGlyphs[3] DISC_INIT(gGearGroupGlyphs, TEXT);
GlyphS gDuelWaitText[WAGER_END_LEN] DISC_INIT(gDuelWaitText, TEXT);
GlyphS gDuelNoWeaponText[PANEL_LEN] DISC_INIT(gDuelNoWeaponText, TEXT);
GlyphS gDuelNoReflectorText[SKILL_NONE_ROWS][PANEL_LEN] DISC_INIT(gDuelNoReflectorText, TEXT);
GlyphS gDuelNoMoneyText[PANEL_LEN] DISC_INIT(gDuelNoMoneyText, TEXT);
s32 gWeaponGroupSizes[3] DISC_INIT(gWeaponGroupSizes, STATS);
s32 gReflectorGroupSizes[3] DISC_INIT(gReflectorGroupSizes, STATS);
s32 gWeaponGroupStarts[3] DISC_INIT(gWeaponGroupStarts, STATS);
s32 gReflectorGroupStarts[3] DISC_INIT(gReflectorGroupStarts, STATS);
GlyphS gDuelRematchText[3][HEAD_RESULT_LEN] DISC_INIT(gDuelRematchText, TEXT);
GlyphS gDuelEndText[3][HEAD_RESULT_LEN] DISC_INIT(gDuelEndText, TEXT);
GlyphS gCardSavingText[2][PANEL_LEN] DISC_INIT(gCardSavingText, TEXT);
GlyphS gCardSaveFailedText[2][PANEL_LEN] DISC_INIT(gCardSaveFailedText, TEXT);
GlyphS gCardSaveDoneText[2][PANEL_LEN] DISC_INIT(gCardSaveDoneText, TEXT);
u8 gMenuFramePalettes[14] DISC_INIT(gMenuFramePalettes, ANIMATION);
/* Type not known: no C reads it. */
u8 D_800AB13C[4] DISC_INIT(D_800AB13C, UNKNOWN);
ModeStep gVmSubStep DISC_INIT(gVmSubStep, STATE);
/* Type not known: no C reads it. */
u8 D_800AB14C[0x14] DISC_INIT(D_800AB14C, UNKNOWN);
#ifndef VERSION_JP
s32 gCardPanelFlags[2] DISC_INIT(gCardPanelFlags, STATE);
#endif
s32 gCardBothReady[1] DISC_INIT(gCardBothReady, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800AB16C[12] DISC_INIT(D_800AB16C, UNKNOWN);
#else
u8 D_800AB16C[4] DISC_INIT(D_800AB16C, UNKNOWN);
#endif
ListCursor gCardListCursors[2] DISC_INIT(gCardListCursors, STATE);
s32 D_800AB190[2] DISC_INIT(D_800AB190, STATE);
s32 gMenuFrameTimer DISC_INIT(gMenuFrameTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800AB19C[4] DISC_INIT(D_800AB19C, UNKNOWN);
s32 gPanelQuitFlags[2] DISC_INIT(gPanelQuitFlags, STATE);
/* Type not known: no C reads it. */
u8 D_800AB1A8[8] DISC_INIT(D_800AB1A8, UNKNOWN);
s32 gDuelCursors[2][16] DISC_INIT(gDuelCursors, STATE);
s32 gDuelWinner DISC_INIT(gDuelWinner, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8AE4_jp[4] DISC_INIT(D_800A8AE4_jp, UNKNOWN);
#endif
void (*gDuelStepFunc)(void) DISC_INIT(gDuelStepFunc, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8AEC_jp[4] DISC_INIT(D_800A8AEC_jp, UNKNOWN);
#endif
DuelWager gDuelWagers[2] DISC_INIT(gDuelWagers, STATE);
s32 gDuelLoserBroke DISC_INIT(gDuelLoserBroke, STATE);
/* Type not known: no C reads it. */
u8 D_800AB28C[4] DISC_INIT(D_800AB28C, UNKNOWN);
CardPanel gCardPanels[2] DISC_INIT(gCardPanels, STATE);
s32 gDuelResultVars[10] DISC_INIT(gDuelResultVars, STATE);
/* Type not known: no C reads it. */
u8 D_800AB308[0x14] DISC_INIT(D_800AB308, UNKNOWN);

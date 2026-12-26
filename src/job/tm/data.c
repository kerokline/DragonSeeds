/* The data of JOB/TM.X: US 0x800A6214-0x800A8BE8, JP 0x800A42C8-0x800A61B8, and
   the file name at the start of the image. The strings of the card panels are
   in data_load.c and data_save.c, because C jump tables are between them. The
   values come from the disc (docs/native-data.md). The order of the objects is
   their order in the image. */
#include "tm.h"

#define DISC_DATA "job/tm/data.h"
#include "disc_data.h"

DISC_CONST u8 D_8009D718[10] DISC_INIT(D_8009D718, FILES);
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
/* No C of TM reads it. The bytes are those of gWeaponStats of JOB/VM.X. */
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
/* No C of TM reads it. The bytes are those of gReflectorStats of JOB/VM.X. */
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
GlyphS gSpeciesNames[30][SPECIES_NAME_LEN] DISC_INIT(gSpeciesNames, NAMES);
IconTim gSaveIcons[3] DISC_INIT(gSaveIcons, SPRITE);
#ifdef VERSION_JP
GlyphS gMonthNames[4] DISC_INIT(gMonthNames, NAMES);
#else
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
#endif
DigitUv gDigitUv[10] DISC_INIT(gDigitUv, SPRITE);
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
#ifndef VERSION_JP
NamePlace gSpeciesNamePlaces[30] DISC_INIT(gSpeciesNamePlaces, LAYOUT);
#endif
s16 gCardWaitPictures[2][4] DISC_INIT(gCardWaitPictures, SPRITE);
MenuButton gMenuButtons[7] DISC_INIT(gMenuButtons, LAYOUT);
void (*gTradeSteps[5])(void) DISC_INIT(gTradeSteps, FUNCTIONS);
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
GlyphS gCardWaitText[2][PANEL_SHORT_LEN] DISC_INIT(gCardWaitText, TEXT);
GlyphS gCardMissingText[4][PANEL_LEN] DISC_INIT(gCardMissingText, TEXT);
GlyphS gCardRemovedText[2][PANEL_LEN] DISC_INIT(gCardRemovedText, TEXT);
GlyphS gTradeOfferHeadText[2][HEAD_OFFER_LEN] DISC_INIT(gTradeOfferHeadText, TEXT);
GlyphS gTradeEmptySlotText[OFFER_NONE_LEN] DISC_INIT(gTradeEmptySlotText, TEXT);
GlyphS gTradeLabels[2][OFFER_LABEL_LEN] DISC_INIT(gTradeLabels, TEXT);
s16 gTradeLabelX[2] DISC_INIT(gTradeLabelX, LAYOUT);
GlyphS gTradeWaitText[OFFER_END_LEN] DISC_INIT(gTradeWaitText, TEXT);
GlyphS gTradeDoneText[3][HEAD_OFFER_LEN] DISC_INIT(gTradeDoneText, TEXT);
GlyphS gCardSavingText[2][PANEL_LEN] DISC_INIT(gCardSavingText, TEXT);
GlyphS gCardSaveFailedText[2][PANEL_LEN] DISC_INIT(gCardSaveFailedText, TEXT);
GlyphS gCardSaveDoneText[2][PANEL_LEN] DISC_INIT(gCardSaveDoneText, TEXT);
u8 gMenuFramePalettes[14] DISC_INIT(gMenuFramePalettes, ANIMATION);
GlyphS gTradeStatLabels[4][STAT_NAME_LEN] DISC_INIT(gTradeStatLabels, TEXT);
#ifndef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8ABC[4] DISC_INIT(D_800A8ABC, UNKNOWN);
#endif
TradeWork gTradeWork[2] DISC_INIT(gTradeWork, STATE);
s32 gCardBothReady[1] DISC_INIT(gCardBothReady, STATE);
/* Type not known: no C reads it. */
u8 D_800A8AE4[12] DISC_INIT(D_800A8AE4, UNKNOWN);
ListCursor gCardListCursors[2] DISC_INIT(gCardListCursors, STATE);
ModeStep gTmSubStep DISC_INIT(gTmSubStep, STATE);
/* Type not known: no C reads it. */
u8 D_800A8B18[0x18] DISC_INIT(D_800A8B18, UNKNOWN);
#ifndef VERSION_JP
s32 gCardPanelFlags[2] DISC_INIT(gCardPanelFlags, STATE);
#endif
s32 gMenuFrameTimer DISC_INIT(gMenuFrameTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800A8B3C[4] DISC_INIT(D_800A8B3C, UNKNOWN);
s32 gPanelQuitFlags[2] DISC_INIT(gPanelQuitFlags, STATE);
void (*gTradeStepFunc)(void) DISC_INIT(gTradeStepFunc, STATE);
/* Type not known: no C reads it. */
u8 D_800A8B4C[4] DISC_INIT(D_800A8B4C, UNKNOWN);
TradeOffer gTradeOffers[2] DISC_INIT(gTradeOffers, STATE);
CardPanel gCardPanels[2] DISC_INIT(gCardPanels, STATE);
s32 gTradeResultCursor DISC_INIT(gTradeResultCursor, STATE);
/* Type not known: no C reads it. */
u8 D_800A8BDC[12] DISC_INIT(D_800A8BDC, UNKNOWN);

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
IconTim D_800A7E3C[3] DISC_INIT(D_800A7E3C, SPRITE);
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
s16 D_800A823C[2][4] DISC_INIT(D_800A823C, SPRITE);
MenuButton gMenuButtons[7] DISC_INIT(gMenuButtons, LAYOUT);
void (*gTradeSteps[5])(void) DISC_INIT(gTradeSteps, FUNCTIONS);
Rect16 gPictureRects[7] DISC_INIT(gPictureRects, SPRITE);
GlyphS D_800A8308[3][HEAD_LEN] DISC_INIT(D_800A8308, TEXT);
GlyphS D_800A8398[3][HEAD_LEN] DISC_INIT(D_800A8398, TEXT);
GlyphS D_800A8428[4] DISC_INIT(D_800A8428, TEXT);
GlyphS D_800A8430[3][HEAD_LEN] DISC_INIT(D_800A8430, TEXT);
GlyphS D_800A84C0[2][PANEL_LEN] DISC_INIT(D_800A84C0, TEXT);
GlyphS D_800A8500[2][PANEL_LEN] DISC_INIT(D_800A8500, TEXT);
GlyphS D_800A8540[2][PANEL_LEN] DISC_INIT(D_800A8540, TEXT);
GlyphS D_800A8580[2][PANEL_LEN] DISC_INIT(D_800A8580, TEXT);
GlyphS D_800A85C0[4][PANEL_LEN] DISC_INIT(D_800A85C0, TEXT);
GlyphS D_800A8640[2][PANEL_SHORT_LEN] DISC_INIT(D_800A8640, TEXT);
GlyphS D_800A8680[2][PANEL_SHORT_LEN] DISC_INIT(D_800A8680, TEXT);
GlyphS D_800A86C0[2][PANEL_SHORT_LEN] DISC_INIT(D_800A86C0, TEXT);
GlyphS D_800A8700[2][PANEL_LEN] DISC_INIT(D_800A8700, TEXT);
GlyphS D_800A8740[2][PANEL_SHORT_LEN] DISC_INIT(D_800A8740, TEXT);
GlyphS D_800A8780[4][PANEL_LEN] DISC_INIT(D_800A8780, TEXT);
GlyphS D_800A8800[2][PANEL_LEN] DISC_INIT(D_800A8800, TEXT);
GlyphS D_800A8840[2][HEAD_OFFER_LEN] DISC_INIT(D_800A8840, TEXT);
GlyphS D_800A88A0[OFFER_NONE_LEN] DISC_INIT(D_800A88A0, TEXT);
GlyphS D_800A88C0[2][OFFER_LABEL_LEN] DISC_INIT(D_800A88C0, TEXT);
s16 gTradeLabelX[2] DISC_INIT(gTradeLabelX, LAYOUT);
GlyphS D_800A8904[OFFER_END_LEN] DISC_INIT(D_800A8904, TEXT);
GlyphS D_800A8924[3][HEAD_OFFER_LEN] DISC_INIT(D_800A8924, TEXT);
GlyphS D_800A89B4[2][PANEL_LEN] DISC_INIT(D_800A89B4, TEXT);
GlyphS D_800A89F4[2][PANEL_LEN] DISC_INIT(D_800A89F4, TEXT);
GlyphS D_800A8A34[2][PANEL_LEN] DISC_INIT(D_800A8A34, TEXT);
u8 gMenuFramePalettes[14] DISC_INIT(gMenuFramePalettes, ANIMATION);
GlyphS D_800A8A84[4][STAT_NAME_LEN] DISC_INIT(D_800A8A84, TEXT);
#ifndef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8ABC[4] DISC_INIT(D_800A8ABC, UNKNOWN);
#endif
TradeWork D_800A8AC0[2] DISC_INIT(D_800A8AC0, STATE);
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
void (*D_800A8B48)(void) DISC_INIT(D_800A8B48, STATE);
/* Type not known: no C reads it. */
u8 D_800A8B4C[4] DISC_INIT(D_800A8B4C, UNKNOWN);
TradeOffer gTradeOffers[2] DISC_INIT(gTradeOffers, STATE);
CardPanel gCardPanels[2] DISC_INIT(gCardPanels, STATE);
s32 D_800A8BD8 DISC_INIT(D_800A8BD8, STATE);
/* Type not known: no C reads it. */
u8 D_800A8BDC[12] DISC_INIT(D_800A8BDC, UNKNOWN);

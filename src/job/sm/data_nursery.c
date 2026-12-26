/* The Nursery, JOB/SM.X: .rodata US 0x8009FB9C-0x8009FC1A, JP
   0x8009E998-0x8009EA06; .data US 0x801067A8-0x801098E0, JP
   0x800F7A38-0x800F9232. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_nursery.h"
#include "disc_data.h"

DISC_CONST char gNurseryLabPicturesFile[12] DISC_INIT(gNurseryLabPicturesFile, FILES);
DISC_CONST NurseryTypeNames gNurseryTypeNames DISC_INIT(gNurseryTypeNames, NAMES);
DISC_CONST u8 gBreedSpeciesRates[8][5] DISC_INIT(gBreedSpeciesRates, STATS);
DISC_CONST s8 gBreedCategoryRates[10][5] DISC_INIT(gBreedCategoryRates, STATS);

GlyphS gNurseryMakeFirstText[BY_DISC(22, 19)][DLG_COLS] DISC_INIT(gNurseryMakeFirstText, TEXT);
GlyphS D_80106AEC[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80106AEC, TEXT);
GlyphS D_80106BF8[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80106BF8, TEXT);
GlyphS D_80106D04[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80106D04, TEXT);
GlyphS D_80106E10[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80106E10, TEXT);
GlyphS D_80106F1C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80106F1C, TEXT);
GlyphS D_80107028[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80107028, TEXT);
/* The text of each step: rows of glyphs. */
GlyphS (*gNurseryBoostTexts[7])[DLG_COLS] DISC_INIT(gNurseryBoostTexts, LAYOUT);
GlyphS gNurseryMakeAgainText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gNurseryMakeAgainText, TEXT);
GlyphS gNurseryMakeConfirmText[4][DLG_COLS] DISC_INIT(gNurseryMakeConfirmText, TEXT);
GlyphS gNurseryMakeFirstEndText[BY_DISC(16, 13)][DLG_COLS] DISC_INIT(gNurseryMakeFirstEndText, TEXT);
GlyphS gNurseryLeaveText[4][DLG_COLS] DISC_INIT(gNurseryLeaveText, TEXT);
GlyphS D_8010765C[BY_DISC(49, 31)][DLG_COLS] DISC_INIT(D_8010765C, TEXT);
GlyphS gNurseryMakeText[7][DLG_COLS] DISC_INIT(gNurseryMakeText, TEXT);
GlyphS gNurseryMakeEndText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gNurseryMakeEndText, TEXT);
GlyphS gNurseryMenuText[4][DLG_COLS] DISC_INIT(gNurseryMenuText, TEXT);
GlyphS gNurseryDragonReadyText[BY_DISC(13, 7)][DLG_COLS] DISC_INIT(gNurseryDragonReadyText, TEXT);
GlyphS gNurseryDragonWaitText[BY_DISC(13, 7)][DLG_COLS] DISC_INIT(gNurseryDragonWaitText, TEXT);
GlyphS gNurseryDragonNoneText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gNurseryDragonNoneText, TEXT);
GlyphS gNurseryWaitText[4][DLG_COLS] DISC_INIT(gNurseryWaitText, TEXT);
GlyphS gNurseryNoneText[4][DLG_COLS] DISC_INIT(gNurseryNoneText, TEXT);
GlyphS gNurseryFirstPickupText[7][DLG_COLS] DISC_INIT(gNurseryFirstPickupText, TEXT);
GlyphS gNurseryShowFirstText[BY_DISC(22, 16)][DLG_COLS] DISC_INIT(gNurseryShowFirstText, TEXT);
GlyphS D_80108AC0[4][DLG_COLS] DISC_INIT(D_80108AC0, TEXT);
GlyphS D_80108B58[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80108B58, TEXT);
GlyphS D_80108C64[4][DLG_COLS] DISC_INIT(D_80108C64, TEXT);
GlyphS D_80108CFC[7][DLG_COLS] DISC_INIT(D_80108CFC, TEXT);
GlyphS *gNurseryPickupTexts[4] DISC_INIT(gNurseryPickupTexts, TEXT);
GlyphS D_80108E18[BY_DISC(13, 7)][DLG_COLS] DISC_INIT(D_80108E18, TEXT);
GlyphS D_80109008[BY_DISC(19, 10)][DLG_COLS] DISC_INIT(D_80109008, TEXT);
GlyphS D_801092DC[BY_DISC(16, 10)][DLG_COLS] DISC_INIT(D_801092DC, TEXT);
GlyphS D_8010953C[BY_DISC(7, 10)][DLG_COLS] DISC_INIT(D_8010953C, TEXT);
GlyphS *gNurseryShowTexts[4] DISC_INIT(gNurseryShowTexts, TEXT);
GlyphS gNurseryLatePickupText[7][DLG_COLS] DISC_INIT(gNurseryLatePickupText, TEXT);
GlyphS gNurseryShowLateText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gNurseryShowLateText, TEXT);

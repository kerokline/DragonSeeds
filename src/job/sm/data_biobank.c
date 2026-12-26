/* The Biobank and the phrase of the breeding, JOB/SM.X: .data US
   0x801098E0-0x8010AE40, JP 0x800F9234-0x800F9FB0. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_biobank.h"
#include "disc_data.h"

GlyphS gBiobankFirstText[BY_DISC(16, 19)][DLG_COLS] DISC_INIT(gBiobankFirstText, TEXT);
GlyphS gBiobankText[4][DLG_COLS] DISC_INIT(gBiobankText, TEXT);
GlyphS gBiobankDragonReadyText[4][DLG_COLS] DISC_INIT(gBiobankDragonReadyText, TEXT);
GlyphS gBiobankDragonWaitText[4][DLG_COLS] DISC_INIT(gBiobankDragonWaitText, TEXT);
GlyphS gBiobankDragonText[4][DLG_COLS] DISC_INIT(gBiobankDragonText, TEXT);
GlyphS gBiobankNoDragonReadyText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gBiobankNoDragonReadyText, TEXT);
GlyphS gBiobankNoDragonWaitText[7][DLG_COLS] DISC_INIT(gBiobankNoDragonWaitText, TEXT);
GlyphS gBiobankNoDragonText[4][DLG_COLS] DISC_INIT(gBiobankNoDragonText, TEXT);
GlyphS gBiobankMenuText[4][DLG_COLS] DISC_INIT(gBiobankMenuText, TEXT);
GlyphS gBiobankLeaveText[4][DLG_COLS] DISC_INIT(gBiobankLeaveText, TEXT);
GlyphS D_8010A1F0[BY_DISC(28, 25)][DLG_COLS] DISC_INIT(D_8010A1F0, TEXT);
GlyphS gBiobankHelpText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gBiobankHelpText, TEXT);
GlyphS gBiobankSwapText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBiobankSwapText, TEXT);
GlyphS gBiobankStoreText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBiobankStoreText, TEXT);
GlyphS gBiobankReviveText[4][DLG_COLS] DISC_INIT(gBiobankReviveText, TEXT);
GlyphS gBiobankNoMemoryText[BY_DISC(4, 3)][DLG_COLS] DISC_INIT(gBiobankNoMemoryText, TEXT);
GlyphS gBiobankRemakeText[4][DLG_COLS] DISC_INIT(gBiobankRemakeText, TEXT);
GlyphS D_8010AB74[4][DLG_COLS] DISC_INIT(D_8010AB74, TEXT);
GlyphS D_8010AC0C[7][DLG_COLS] DISC_INIT(D_8010AC0C, TEXT);
GlyphS *gRemakeResultTexts[2] DISC_INIT(gRemakeResultTexts, TEXT);
GlyphS gBiobankCocoonText[4][DLG_COLS] DISC_INIT(gBiobankCocoonText, TEXT);
#ifdef VERSION_JP
GlyphS gBreedPhraseHelpText[2][DLG_COLS] DISC_INIT(gBreedPhraseHelpText, TEXT);
#endif
GlyphS gBiobankButtonLabels[3][BY_DISC(10, 13)] DISC_INIT(gBiobankButtonLabels, TEXT);
#ifdef VERSION_JP
u8 gBreedPhraseAccepted DISC_INIT(gBreedPhraseAccepted, STATE);
#endif
/* The phrase of the breeding: the step, the masks and the last value of each
   digit. */
u16 gBreedPhraseSteps[3] DISC_INIT(gBreedPhraseSteps, MODE);
u16 gBreedPhraseMasks[6] DISC_INIT(gBreedPhraseMasks, MODE);
s16 gBreedPhraseLast[3] DISC_INIT(gBreedPhraseLast, MODE);
/* The place of each choice in the texture. The bytes are those of gChoiceTextUv
   of the exe. */
u16 gChoiceRects[4][4] DISC_INIT(gChoiceRects, SPRITE);
u8 gTankFlashDir DISC_INIT(gTankFlashDir, STATE);
u8 gTankFlashCount DISC_INIT(gTankFlashCount, STATE);
s16 gTankPassCount DISC_INIT(gTankPassCount, STATE);
/* The explanation of each room (Lab_Explain). */
GlyphS *gLabExplainTexts[3] DISC_INIT(gLabExplainTexts, TEXT);

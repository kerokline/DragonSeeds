/* The Clone Lab, JOB/SM.X: .rodata US 0x8009FC80-0x8009FC8C, JP
   0x8009EA6C-0x8009EA78; .data US 0x80100BD0-0x80101FD0, JP
   0x800F4A50-0x800F5542. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_lab.h"
#include "disc_data.h"

DISC_CONST LabSteps gLabExplainSteps DISC_INIT(gLabExplainSteps, MODE);

/* The state of the menus of the shops and of the lab. */
u8 gShopSlideStep DISC_INIT(gShopSlideStep, STATE);
u8 gShopMenuOpen DISC_INIT(gShopMenuOpen, STATE);
u8 gShopMenuCursor DISC_INIT(gShopMenuCursor, STATE);
s32 gChoiceFrames DISC_INIT(gChoiceFrames, STATE);
u8 gChoiceCursor DISC_INIT(gChoiceCursor, STATE);
u8 gBreedPhraseCursor DISC_INIT(gBreedPhraseCursor, STATE);
u8 gBreedTanksReady DISC_INIT(gBreedTanksReady, STATE);
s16 gNameEntryX DISC_INIT(gNameEntryX, STATE);
u8 gNurseryBoostCursor DISC_INIT(gNurseryBoostCursor, STATE);
s32 gBreedSpecies DISC_INIT(gBreedSpecies, STATE);
u8 gBreedNameSum DISC_INIT(gBreedNameSum, STATE);
u8 gRemakeReady DISC_INIT(gRemakeReady, STATE);
s16 gBreedPhrase DISC_INIT(gBreedPhrase, STATE);
s16 gBreedPhraseFlags DISC_INIT(gBreedPhraseFlags, STATE);
/* The items of each menu, and their size (Shop_DrawMenu). */
u8 gReceptionMenuRects[4][4] DISC_INIT(gReceptionMenuRects, SPRITE);
u8 gBreedMenuRects[4][4] DISC_INIT(gBreedMenuRects, SPRITE);
u8 gBiobankMenuRects[4][4] DISC_INIT(gBiobankMenuRects, SPRITE);
u8 gNurseryMenuRects[4][4] DISC_INIT(gNurseryMenuRects, SPRITE);
/* The model of each kind and stage again. The bytes are those of gModelForms. */
u8 gBreedModelForms[12][6] DISC_INIT(gBreedModelForms, STATS);
void (*gLabRoomFuncs[5])(void) DISC_INIT(gLabRoomFuncs, FUNCTIONS);
void (*gReceptionSteps[4])(void) DISC_INIT(gReceptionSteps, FUNCTIONS);
void (*gBreedSteps[8])(void) DISC_INIT(gBreedSteps, FUNCTIONS);
void (*gBiobankSteps[4])(void) DISC_INIT(gBiobankSteps, FUNCTIONS);
void (*gNurserySteps[5])(void) DISC_INIT(gNurserySteps, FUNCTIONS);
u8 gBreedNameCategory DISC_INIT(gBreedNameCategory, STATE);
u8 gDlgLineDone DISC_INIT(gDlgLineDone, STATE);
GlyphS D_80100CE0[BY_DISC(13, 10)][DLG_COLS] DISC_INIT(D_80100CE0, TEXT);
GlyphS gReceptionFirstTalkText[BY_DISC(37, 22)][DLG_COLS] DISC_INIT(gReceptionFirstTalkText, TEXT);
GlyphS gReceptionGreetNameText[4][DLG_COLS] DISC_INIT(gReceptionGreetNameText, TEXT);
GlyphS *gReceptionGreetTexts[2] DISC_INIT(gReceptionGreetTexts, TEXT);
GlyphS gReceptionDragonReadyText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gReceptionDragonReadyText, TEXT);
GlyphS gReceptionDragonWaitText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gReceptionDragonWaitText, TEXT);
GlyphS gReceptionDragonText[4][DLG_COLS] DISC_INIT(gReceptionDragonText, TEXT);
GlyphS gReceptionNoDragonReadyText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gReceptionNoDragonReadyText, TEXT);
GlyphS gReceptionNoDragonWaitText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gReceptionNoDragonWaitText, TEXT);
GlyphS gReceptionNoDragonText[4][DLG_COLS] DISC_INIT(gReceptionNoDragonText, TEXT);
GlyphS gReceptionMenuText[4][DLG_COLS] DISC_INIT(gReceptionMenuText, TEXT);
GlyphS gReceptionLeaveText[4][DLG_COLS] DISC_INIT(gReceptionLeaveText, TEXT);
GlyphS gReceptionCocoonText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gReceptionCocoonText, TEXT);
GlyphS gBreedIntroFirstText[BY_DISC(22, 25)][DLG_COLS] DISC_INIT(gBreedIntroFirstText, TEXT);

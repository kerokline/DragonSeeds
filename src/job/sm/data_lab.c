/* The Clone Lab, JOB/SM.X: .rodata US 0x8009FC80-0x8009FC8C, JP
   0x8009EA6C-0x8009EA78; .data US 0x80100BD0-0x80101FD0, JP
   0x800F4A50-0x800F5542. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_lab.h"
#include "disc_data.h"

DISC_CONST LabSteps D_8009FC80 DISC_INIT(D_8009FC80, MODE);

/* The state of the menus of the shops and of the lab. */
u8 gShopSlideStep DISC_INIT(gShopSlideStep, STATE);
u8 gShopMenuOpen DISC_INIT(gShopMenuOpen, STATE);
u8 gShopMenuCursor DISC_INIT(gShopMenuCursor, STATE);
s32 gChoiceFrames DISC_INIT(gChoiceFrames, STATE);
u8 gChoiceCursor DISC_INIT(gChoiceCursor, STATE);
u8 gBreedPhraseCursor DISC_INIT(gBreedPhraseCursor, STATE);
u8 D_80100BDA DISC_INIT(D_80100BDA, STATE);
s16 gNameEntryX DISC_INIT(gNameEntryX, STATE);
u8 D_80100BDE DISC_INIT(D_80100BDE, STATE);
s32 gBreedSpecies DISC_INIT(gBreedSpecies, STATE);
u8 gBreedNameSum DISC_INIT(gBreedNameSum, STATE);
u8 D_80100BE5 DISC_INIT(D_80100BE5, STATE);
s16 gBreedPhrase DISC_INIT(gBreedPhrase, STATE);
s16 D_80100BE8 DISC_INIT(D_80100BE8, STATE);
/* The items of each menu, and their size (Shop_DrawMenu). */
u8 D_80100BEC[4][4] DISC_INIT(D_80100BEC, SPRITE);
u8 D_80100BFC[4][4] DISC_INIT(D_80100BFC, SPRITE);
u8 D_80100C0C[4][4] DISC_INIT(D_80100C0C, SPRITE);
u8 D_80100C1C[4][4] DISC_INIT(D_80100C1C, SPRITE);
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
GlyphS D_80100ED0[BY_DISC(37, 22)][DLG_COLS] DISC_INIT(D_80100ED0, TEXT);
GlyphS D_80101450[4][DLG_COLS] DISC_INIT(D_80101450, TEXT);
GlyphS *D_801014E8[2] DISC_INIT(D_801014E8, TEXT);
GlyphS D_801014F0[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801014F0, TEXT);
GlyphS D_801015FC[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801015FC, TEXT);
GlyphS D_80101708[4][DLG_COLS] DISC_INIT(D_80101708, TEXT);
GlyphS D_801017A0[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801017A0, TEXT);
GlyphS D_801018AC[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801018AC, TEXT);
GlyphS D_801019B8[4][DLG_COLS] DISC_INIT(D_801019B8, TEXT);
GlyphS D_80101A50[4][DLG_COLS] DISC_INIT(D_80101A50, TEXT);
GlyphS D_80101AE8[4][DLG_COLS] DISC_INIT(D_80101AE8, TEXT);
GlyphS D_80101B80[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80101B80, TEXT);
GlyphS D_80101C8C[BY_DISC(22, 25)][DLG_COLS] DISC_INIT(D_80101C8C, TEXT);

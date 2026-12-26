/* The data of JOB/DM.X before the data of the MDEC library: US
   0x800A954C-0x800B13C8, JP 0x800A76AC-0x800ADBDC, and the strings at the
   start of the image. The work variables are in data_work.c. The other strings
   are in data_models.c, data_newgame.c, data_loadgame.c, data_scenes.c,
   data_entry.c and data_movie.c, because C jump tables are between them. The
   values come from the disc (docs/native-data.md). The order of the objects is
   their order in the image. */
#include "dm.h"

#define DISC_DATA "job/dm/data.h"
#include "disc_data.h"

/* The characters of the name entry: one Shift-JIS string for each cell.
   gNameCellChars points to them. */
DISC_CONST char gNameChars[NAME_CHARS_1][4] DISC_INIT(gNameChars, STRING);
/* The same. The first string is the blank that NameEntry_Run writes. */
DISC_CONST char gNameCharsBlank[NAME_CHARS_2][4] DISC_INIT(gNameCharsBlank, STRING);
DISC_CONST char gTitlePicturesFile[10] DISC_INIT(gTitlePicturesFile, FILES);
/* The bytes are those of gTypeNames of JOB/VM.X. */
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
/* No C of DM reads it. The bytes are those of gWeaponNames of JOB/VM.X. */
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
/* No C of DM reads it. The bytes are those of gReflectorNames of JOB/VM.X. */
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
/* The bytes are those of gWeaponStats of JOB/VM.X. */
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
/* The bytes are those of gReflectorStats of JOB/VM.X. */
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
/* The grids of the name entry. JP has one for each page. */
GlyphS gNameGrids[NAME_GRIDS][9][10] DISC_INIT(gNameGrids, TEXT);
/* The grid of each page. On US the three pages have the same grid. */
GlyphS (*gNameGridPages[3])[10] DISC_INIT(gNameGridPages, LAYOUT);
/* The character of each cell: 3 pages of 9 rows of 10. */
const char *gNameCellChars[270] DISC_INIT(gNameCellChars, STRING);
/* The names of the pages. No C reads the last row of JP. */
GlyphS gNamePageLabels[NAME_PAGE_ROWS][4] DISC_INIT(gNamePageLabels, TEXT);
/* No C of DM reads it. The bytes are those of gRosterProductIds of JOB/CM.X. */
s32 gRosterProductIds[32] DISC_INIT(gRosterProductIds, STATS);
/* The bytes are those of gRosterNames of JOB/CM.X. */
GlyphS gRosterNames[ROSTER_LEN][ROSTER_NAME_LEN] DISC_INIT(gRosterNames, NAMES);
/* The bytes are those of gRosterForms of JOB/CM.X. */
RosterForm gRosterForms[ROSTER_LEN] DISC_INIT(gRosterForms, STATS);
/* The bytes are those of gRosterStats of JOB/CM.X. */
RosterStats gRosterStats[ROSTER_LEN] DISC_INIT(gRosterStats, STATS);
/* The next values of gMode: the mode in the low half, and 1 in the high
   half. */
s32 gModeWordStory DISC_INIT(gModeWordStory, MODE);
/* No C reads it. It has the form of the word before it. */
s32 D_800AFCA8 DISC_INIT(D_800AFCA8, UNKNOWN);
s32 gModeWordVm DISC_INIT(gModeWordVm, MODE);
s32 gModeWordCm DISC_INIT(gModeWordCm, MODE);
s32 gModeWordTm DISC_INIT(gModeWordTm, MODE);
/* No C reads them. They have the form of the word before them. */
s32 D_800AFCB8[3] DISC_INIT(D_800AFCB8, UNKNOWN);
/* The first values of gStoryState. */
s32 gStoryStartWords[2] DISC_INIT(gStoryStartWords, MODE);
Rect32 gTitlePicturePlaces[7] DISC_INIT(gTitlePicturePlaces, SPRITE);
RECT gNewGamePicturePlaces[10] DISC_INIT(gNewGamePicturePlaces, SPRITE);
u8 gDemoStages[3] DISC_INIT(gDemoStages, STATS);
DemoDragon gDemoDragons[12] DISC_INIT(gDemoDragons, STATS);
DemoStats gDemoStats[2] DISC_INIT(gDemoStats, STATS);
/* Seven boxes of 8 bytes: x, y, w, h, u, v, the size of the frame, and a zero
   that no C reads. */
u8 gTitleItemRects[56] DISC_INIT(gTitleItemRects, LAYOUT);
/* The item at each place of the menu. The C reads the first four rows. */
u8 gTitleItemGrid[7][3] DISC_INIT(gTitleItemGrid, LAYOUT);
u8 gTitleGlowPalettes[14] DISC_INIT(gTitleGlowPalettes, ANIMATION);
s32 gDebugXaTracks[45] DISC_INIT(gDebugXaTracks, SOUND);
Rect16 gOptionsItemUvs[3] DISC_INIT(gOptionsItemUvs, SPRITE);
#ifndef VERSION_JP
Rect16 gOptionsPicturePlaces[3] DISC_INIT(gOptionsPicturePlaces, SPRITE);
#endif
ModelPick gDebugForms[20] DISC_INIT(gDebugForms, MODEL);
s16 gDebugSpecies[8] DISC_INIT(gDebugSpecies, MODEL);
GlyphS gDebugSpeciesNames[8][5] DISC_INIT(gDebugSpeciesNames, NAMES);
GlyphS gDebugFormNames[20][5] DISC_INIT(gDebugFormNames, NAMES);
/* The bytes are those of gModelForms of JOB/VM.X. */
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
GlyphS gDebugBodyLabels[4][2] DISC_INIT(gDebugBodyLabels, TEXT);
GlyphS gDebugBodyUnits[4] DISC_INIT(gDebugBodyUnits, TEXT);
/* The C draws the first five rows. */
GlyphS gDebugStatLabels[6][4] DISC_INIT(gDebugStatLabels, TEXT);
/* The C draws the first five glyphs. */
GlyphS gDebugStatUnits[6] DISC_INIT(gDebugStatUnits, TEXT);
#ifdef VERSION_JP
GlyphS gNewGameCardText_jp[4][20] DISC_INIT(gNewGameCardText_jp, TEXT);
GlyphS gNewGameHasSaveText_jp[4][20] DISC_INIT(gNewGameHasSaveText_jp, TEXT);
#else
GlyphS gNewGameNoCardText[4][36] DISC_INIT(gNewGameNoCardText, TEXT);
GlyphS gNewGameCardFullText[4][36] DISC_INIT(gNewGameCardFullText, TEXT);
GlyphS gNewGameHasSaveText[4][36] DISC_INIT(gNewGameHasSaveText, TEXT);
GlyphS *gNewGameCardTexts[4] DISC_INIT(gNewGameCardTexts, TEXT);
#endif
GlyphS gNewGameYesNoText[CARD_END_LEN] DISC_INIT(gNewGameYesNoText, TEXT);
GlyphS gLoadGameCheckText[3][MSG_LEN] DISC_INIT(gLoadGameCheckText, TEXT);
GlyphS gLoadGameNoCardText[3][MSG_LEN] DISC_INIT(gLoadGameNoCardText, TEXT);
GlyphS gLoadGameReadErrorText[3][MSG_LEN] DISC_INIT(gLoadGameReadErrorText, TEXT);
GlyphS gLoadGameNoSaveText[3][MSG_LEN] DISC_INIT(gLoadGameNoSaveText, TEXT);
GlyphS gLoadGameFailedText[3][MSG_LEN] DISC_INIT(gLoadGameFailedText, TEXT);
GlyphS gLoadGameSelectText[3][MSG_LEN] DISC_INIT(gLoadGameSelectText, TEXT);
GlyphS gLoadGameConfirmText[3][MSG_LEN] DISC_INIT(gLoadGameConfirmText, TEXT);
GlyphS gLoadGameLoadingText[3][MSG_LEN] DISC_INIT(gLoadGameLoadingText, TEXT);
GlyphS gLoadGameKeepCardText[2][HELP_LEN] DISC_INIT(gLoadGameKeepCardText, TEXT);
GlyphS gLoadGameSaveHelpText[2][ASK_LEN] DISC_INIT(gLoadGameSaveHelpText, TEXT);
GlyphS *gLoadGameTexts[8] DISC_INIT(gLoadGameTexts, TEXT);
#ifdef VERSION_JP
GlyphS gMonthNames[4] DISC_INIT(gMonthNames, NAMES);
#else
/* The bytes are those of gMonthNames of JOB/VM.X. */
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
#endif
GlyphS gCardSlotLabel[4] DISC_INIT(gCardSlotLabel, TEXT);
/* The bytes are those of gDigitUv of JOB/VM.X. */
DigitUv gDigitUv[10] DISC_INIT(gDigitUv, SPRITE);
Glyph gNewGameTownText[NEW_GAME_TOWN_TEXT_LEN] DISC_INIT(gNewGameTownText, TEXT);
Glyph gNewGameGreetingText[NEW_GAME_GREETING_TEXT_LEN] DISC_INIT(gNewGameGreetingText, TEXT);
Glyph gNewGameAfterNameText[NEW_GAME_AFTER_NAME_TEXT_LEN] DISC_INIT(gNewGameAfterNameText, TEXT);
Glyph gNewGameDragonText[NEW_GAME_DRAGON_TEXT_LEN] DISC_INIT(gNewGameDragonText, TEXT);
Glyph gNewGameQuestion1Text[NEW_GAME_QUESTION1_TEXT_LEN] DISC_INIT(gNewGameQuestion1Text, TEXT);
Glyph gNewGameAnswerEarlyText[NEW_GAME_ANSWER_EARLY_TEXT_LEN] DISC_INIT(gNewGameAnswerEarlyText, TEXT);
Glyph gNewGameAnswerLateText[NEW_GAME_ANSWER_LATE_TEXT_LEN] DISC_INIT(gNewGameAnswerLateText, TEXT);
Glyph gNewGameQuestion2Text[NEW_GAME_QUESTION2_TEXT_LEN] DISC_INIT(gNewGameQuestion2Text, TEXT);
Glyph gNewGameQuestion3Text[NEW_GAME_QUESTION3_TEXT_LEN] DISC_INIT(gNewGameQuestion3Text, TEXT);
Glyph gNewGameQuestion4Text[NEW_GAME_QUESTION4_TEXT_LEN] DISC_INIT(gNewGameQuestion4Text, TEXT);
Glyph gNewGameQuestion5Text[NEW_GAME_QUESTION5_TEXT_LEN] DISC_INIT(gNewGameQuestion5Text, TEXT);
Glyph *gNewGameAnswers[5] DISC_INIT(gNewGameAnswers, TEXT);
Glyph *gNewGameQuestions[5] DISC_INIT(gNewGameQuestions, TEXT);
SceneBand gNewGameBands[3] DISC_INIT(gNewGameBands, SPRITE);
s16 gDmChoiceLabelRows[5] DISC_INIT(gDmChoiceLabelRows, LAYOUT);
u16 gPrologueRows1[PROLOGUE_ROWS1_LEN][2] DISC_INIT(gPrologueRows1, SPRITE);
u16 gPrologueRows2[PROLOGUE_ROWS2_LEN][2] DISC_INIT(gPrologueRows2, SPRITE);
u16 gPrologueRows3[PROLOGUE_ROWS3_LEN][2] DISC_INIT(gPrologueRows3, SPRITE);
u16 gPrologueRows4[PROLOGUE_ROWS4_LEN][2] DISC_INIT(gPrologueRows4, SPRITE);
u16 gPrologueRows5[PROLOGUE_ROWS5_LEN][2] DISC_INIT(gPrologueRows5, SPRITE);
u16 gPrologueRows6[PROLOGUE_ROWS6_LEN][2] DISC_INIT(gPrologueRows6, SPRITE);
s32 gMovieWidth DISC_INIT(gMovieWidth, STATE);
s32 gMovieHeight DISC_INIT(gMovieHeight, STATE);
/* The four functions are empty. The US table has two of them, and the JP table
   has the other two. */
void (*gUnused_StubFuncs[2])(void) DISC_INIT(gUnused_StubFuncs, FUNCTIONS);

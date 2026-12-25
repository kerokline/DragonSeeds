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
   D_800AAF64 points to them. */
DISC_CONST char D_8009D718[NAME_CHARS_1][4] DISC_INIT(D_8009D718, STRING);
/* The same. The first string is the blank that NameEntry_Run writes. */
DISC_CONST char D_8009D7E8[NAME_CHARS_2][4] DISC_INIT(D_8009D7E8, STRING);
DISC_CONST char D_8009D854[10] DISC_INIT(D_8009D854, FILES);
/* The bytes are those of gTypeNames of JOB/VM.X. */
GlyphS D_800A954C[4][TYPE_NAME_LEN] DISC_INIT(D_800A954C, NAMES);
/* No C of DM reads it. The bytes are those of gWeaponNames of JOB/VM.X. */
GlyphS D_800A9584[100][GEAR_NAME_LEN] DISC_INIT(D_800A9584, NAMES);
/* No C of DM reads it. The bytes are those of gReflectorNames of JOB/VM.X. */
GlyphS D_800A9EE4[78][GEAR_NAME_LEN] DISC_INIT(D_800A9EE4, NAMES);
/* The bytes are those of gWeaponStats of JOB/VM.X. */
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
/* The bytes are those of gReflectorStats of JOB/VM.X. */
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
/* The grids of the name entry. JP has one for each page. */
GlyphS D_800AAEA4[NAME_GRIDS][9][10] DISC_INIT(D_800AAEA4, TEXT);
/* The grid of each page. On US the three pages have the same grid. */
GlyphS (*gNameGridPages[3])[10] DISC_INIT(gNameGridPages, LAYOUT);
/* The character of each cell: 3 pages of 9 rows of 10. */
const char *D_800AAF64[270] DISC_INIT(D_800AAF64, STRING);
/* The names of the pages. No C reads the last row of JP. */
GlyphS D_800AB39C[NAME_PAGE_ROWS][4] DISC_INIT(D_800AB39C, TEXT);
/* No C of DM reads it. The bytes are those of gRosterProductIds of JOB/CM.X. */
s32 gRosterProductIds[32] DISC_INIT(gRosterProductIds, STATS);
/* The bytes are those of gRosterNames of JOB/CM.X. */
GlyphS D_800AB424[ROSTER_LEN][ROSTER_NAME_LEN] DISC_INIT(D_800AB424, NAMES);
/* The bytes are those of gRosterForms of JOB/CM.X. */
RosterForm gRosterForms[ROSTER_LEN] DISC_INIT(gRosterForms, STATS);
/* The bytes are those of gRosterStats of JOB/CM.X. */
RosterStats gRosterStats[ROSTER_LEN] DISC_INIT(gRosterStats, STATS);
/* The next values of gMode: the mode in the low half, and 1 in the high
   half. */
s32 D_800AFCA4 DISC_INIT(D_800AFCA4, MODE);
/* No C reads it. It has the form of the word before it. */
s32 D_800AFCA8 DISC_INIT(D_800AFCA8, UNKNOWN);
s32 D_800AFCAC DISC_INIT(D_800AFCAC, MODE);
s32 D_800AFCB0 DISC_INIT(D_800AFCB0, MODE);
s32 D_800AFCB4 DISC_INIT(D_800AFCB4, MODE);
/* No C reads them. They have the form of the word before them. */
s32 D_800AFCB8[3] DISC_INIT(D_800AFCB8, UNKNOWN);
/* The first values of gStoryState. */
s32 D_800AFCC4[2] DISC_INIT(D_800AFCC4, MODE);
Rect32 D_800AFCCC[7] DISC_INIT(D_800AFCCC, SPRITE);
RECT D_800AFD3C[10] DISC_INIT(D_800AFD3C, SPRITE);
u8 gDemoStages[3] DISC_INIT(gDemoStages, STATS);
DemoDragon gDemoDragons[12] DISC_INIT(gDemoDragons, STATS);
DemoStats gDemoStats[2] DISC_INIT(gDemoStats, STATS);
/* Seven boxes of 8 bytes: x, y, w, h, u, v, the size of the frame, and a zero
   that no C reads. */
u8 gTitleItemRects[56] DISC_INIT(gTitleItemRects, LAYOUT);
/* The item at each place of the menu. The C reads the first four rows. */
u8 gTitleItemGrid[7][3] DISC_INIT(gTitleItemGrid, LAYOUT);
u8 D_800AFE20[14] DISC_INIT(D_800AFE20, ANIMATION);
s32 D_800AFE30[45] DISC_INIT(D_800AFE30, SOUND);
Rect16 D_800AFEE4[3] DISC_INIT(D_800AFEE4, SPRITE);
#ifndef VERSION_JP
Rect16 D_800AFEFC[3] DISC_INIT(D_800AFEFC, SPRITE);
#endif
ModelPick D_800AFF14[20] DISC_INIT(D_800AFF14, MODEL);
s16 D_800AFF64[8] DISC_INIT(D_800AFF64, MODEL);
GlyphS D_800AFF74[8][5] DISC_INIT(D_800AFF74, NAMES);
GlyphS D_800AFFC4[20][5] DISC_INIT(D_800AFFC4, NAMES);
/* The bytes are those of gModelForms of JOB/VM.X. */
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
GlyphS D_800B00D4[4][2] DISC_INIT(D_800B00D4, TEXT);
GlyphS D_800B00E4[4] DISC_INIT(D_800B00E4, TEXT);
/* The C draws the first five rows. */
GlyphS D_800B00EC[6][4] DISC_INIT(D_800B00EC, TEXT);
/* The C draws the first five glyphs. */
GlyphS D_800B011C[6] DISC_INIT(D_800B011C, TEXT);
#ifdef VERSION_JP
GlyphS D_800ACFC0_jp[4][20] DISC_INIT(D_800ACFC0_jp, TEXT);
GlyphS D_800AD060_jp[4][20] DISC_INIT(D_800AD060_jp, TEXT);
#else
GlyphS D_800B0128[4][36] DISC_INIT(D_800B0128, TEXT);
GlyphS D_800B0248[4][36] DISC_INIT(D_800B0248, TEXT);
GlyphS D_800B0368[4][36] DISC_INIT(D_800B0368, TEXT);
GlyphS *D_800B0488[4] DISC_INIT(D_800B0488, TEXT);
#endif
GlyphS D_800B0498[CARD_END_LEN] DISC_INIT(D_800B0498, TEXT);
GlyphS D_800B04AC[3][MSG_LEN] DISC_INIT(D_800B04AC, TEXT);
GlyphS D_800B053C[3][MSG_LEN] DISC_INIT(D_800B053C, TEXT);
GlyphS D_800B05CC[3][MSG_LEN] DISC_INIT(D_800B05CC, TEXT);
GlyphS D_800B065C[3][MSG_LEN] DISC_INIT(D_800B065C, TEXT);
GlyphS D_800B06EC[3][MSG_LEN] DISC_INIT(D_800B06EC, TEXT);
GlyphS D_800B077C[3][MSG_LEN] DISC_INIT(D_800B077C, TEXT);
GlyphS D_800B080C[3][MSG_LEN] DISC_INIT(D_800B080C, TEXT);
GlyphS D_800B089C[3][MSG_LEN] DISC_INIT(D_800B089C, TEXT);
GlyphS D_800B092C[2][HELP_LEN] DISC_INIT(D_800B092C, TEXT);
GlyphS D_800B098C[2][ASK_LEN] DISC_INIT(D_800B098C, TEXT);
GlyphS *D_800B09F4[8] DISC_INIT(D_800B09F4, TEXT);
#ifdef VERSION_JP
GlyphS D_800B0A14[4] DISC_INIT(D_800B0A14, NAMES);
#else
/* The bytes are those of gMonthNames of JOB/VM.X. */
GlyphS D_800B0A14[12][9] DISC_INIT(D_800B0A14, NAMES);
#endif
GlyphS D_800B0AEC[4] DISC_INIT(D_800B0AEC, TEXT);
/* The bytes are those of gDigitUv of JOB/VM.X. */
DigitUv D_800B0AF4[10] DISC_INIT(D_800B0AF4, SPRITE);
Glyph D_800B0B1C[TEXT_B0B1C_LEN] DISC_INIT(D_800B0B1C, TEXT);
Glyph D_800B0B7C[TEXT_B0B7C_LEN] DISC_INIT(D_800B0B7C, TEXT);
Glyph D_800B0CD8[TEXT_B0CD8_LEN] DISC_INIT(D_800B0CD8, TEXT);
Glyph D_800B0E20[TEXT_B0E20_LEN] DISC_INIT(D_800B0E20, TEXT);
Glyph D_800B0EA0[TEXT_B0EA0_LEN] DISC_INIT(D_800B0EA0, TEXT);
Glyph D_800B1004[TEXT_B1004_LEN] DISC_INIT(D_800B1004, TEXT);
Glyph D_800B106C[TEXT_B106C_LEN] DISC_INIT(D_800B106C, TEXT);
Glyph D_800B10C8[TEXT_B10C8_LEN] DISC_INIT(D_800B10C8, TEXT);
Glyph D_800B117C[TEXT_B117C_LEN] DISC_INIT(D_800B117C, TEXT);
Glyph D_800B1234[TEXT_B1234_LEN] DISC_INIT(D_800B1234, TEXT);
Glyph D_800B1288[TEXT_B1288_LEN] DISC_INIT(D_800B1288, TEXT);
Glyph *D_800B12B0[5] DISC_INIT(D_800B12B0, TEXT);
Glyph *D_800B12C4[5] DISC_INIT(D_800B12C4, TEXT);
SceneBand D_800B12D8[3] DISC_INIT(D_800B12D8, SPRITE);
s16 gDmChoiceLabelRows[5] DISC_INIT(gDmChoiceLabelRows, LAYOUT);
u16 D_800B1314[ROWS_B1314][2] DISC_INIT(D_800B1314, SPRITE);
u16 D_800B1358[ROWS_B1358][2] DISC_INIT(D_800B1358, SPRITE);
u16 D_800B1364[ROWS_B1364][2] DISC_INIT(D_800B1364, SPRITE);
u16 D_800B1380[ROWS_B1380][2] DISC_INIT(D_800B1380, SPRITE);
u16 D_800B13A0[ROWS_B13A0][2] DISC_INIT(D_800B13A0, SPRITE);
u16 D_800B13B0[ROWS_B13B0][2] DISC_INIT(D_800B13B0, SPRITE);
s32 gMovieWidth DISC_INIT(gMovieWidth, STATE);
s32 gMovieHeight DISC_INIT(gMovieHeight, STATE);
/* The four functions are empty. The US table has two of them, and the JP table
   has the other two. */
void (*D_800B13C0[2])(void) DISC_INIT(D_800B13C0, FUNCTIONS);

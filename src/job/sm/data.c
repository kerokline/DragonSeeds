/* The names and the values of the gear and of the dragons, and the tables of
   the town and of its panels, JOB/SM.X: .data US 0x800DD968-0x800E4F44, JP
   0x800DA974-0x800E093C. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data.h"
#include "disc_data.h"

/* The three frames of the memory card icon. The bytes are those of
   D_800AA324 of JOB/VM.X. */
IconTim D_800DD968[3] DISC_INIT(D_800DD968, SPRITE);
/* The names and the values of the gear. The shops have two more copies of
   the five tables. The bytes are those of the tables of JOB/VM.X. */
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
/* The grids of the name entry. JP has one for each page. */
GlyphS D_800DF500[NAME_GRIDS][9][10] DISC_INIT(D_800DF500, TEXT);
/* The grid of each page. On US the three pages have the same grid. */
GlyphS (*gNameGridPages[3])[10] DISC_INIT(gNameGridPages, LAYOUT);
/* The character of each cell: 3 pages of 9 rows of 10. */
const char *D_800DF5C0[270] DISC_INIT(D_800DF5C0, STRING);
/* The names of the pages. */
GlyphS D_800DF9F8[NAME_PAGE_ROWS][4] DISC_INIT(D_800DF9F8, TEXT);
GlyphS gSpeciesNames[30][SPECIES_NAME_LEN] DISC_INIT(gSpeciesNames, NAMES);
s32 gForestProductIds[32] DISC_INIT(gForestProductIds, STATS);
/* The names of the wild dragons. The bytes are those of gRosterNames of
   JOB/CM.X. */
GlyphS gRosterNames[464][FOREST_NAME_LEN] DISC_INIT(gRosterNames, NAMES);
WildForm gWildDragonForms[464] DISC_INIT(gWildDragonForms, STATS);
WildStats gWildDragonStats[464] DISC_INIT(gWildDragonStats, STATS);
GlyphS gStageNames[8][STAGE_NAME_LEN] DISC_INIT(gStageNames, NAMES);
/* Single glyphs of the panels. */
GlyphS gPanelGlyphs[9] DISC_INIT(gPanelGlyphs, TEXT);
/* The model of each kind and stage. The bytes are those of gModelForms of
   JOB/VM.X. */
u8 gModelForms[12][6] DISC_INIT(gModelForms, STATS);
u8 gDragonClassTable[3][6] DISC_INIT(gDragonClassTable, STATS);
u8 gStageNameIndex[3][6] DISC_INIT(gStageNameIndex, NAMES);
/* No C reads it. */
s32 D_800E4704[10] DISC_INIT(D_800E4704, UNKNOWN);
#ifdef VERSION_JP
/* One glyph for each unit of the date. */
GlyphS D_800E0318_jp[4] DISC_INIT(D_800E0318_jp, TEXT);
#endif
GlyphS D_800E472C[6][STAT_LABEL_LEN] DISC_INIT(D_800E472C, TEXT);
#ifdef VERSION_JP
GlyphS D_800E0350_jp[2] DISC_INIT(D_800E0350_jp, TEXT);
GlyphS D_800E0354_jp[4] DISC_INIT(D_800E0354_jp, TEXT);
#endif
GlyphS D_800E4780[4][RANK_LABEL_LEN] DISC_INIT(D_800E4780, TEXT);
GlyphS D_800E47B0[4] DISC_INIT(D_800E47B0, TEXT);
GlyphS D_800E47B8[8][GEAR_LABEL_LEN] DISC_INIT(D_800E47B8, TEXT);
/* The unit after each number of the gear panel. */
GlyphS D_800E4848[8] DISC_INIT(D_800E4848, TEXT);
/* The place of each number of the attribute panel. */
DrawPos gStatusNumberPos[5] DISC_INIT(gStatusNumberPos, LAYOUT);
/* The number of days of each month. */
s16 gMonthDays[12] DISC_INIT(gMonthDays, STATS);
const char *D_800E4884[16] DISC_INIT(D_800E4884, STRING);
/* The next three tables have one word for each place of the town. */
/* The background picture (Tim_LoadBackground). */
s32 gTownBackgrounds[8] DISC_INIT(gTownBackgrounds, SPRITE);
/* The portrait (Portrait_Load). */
s32 gTownPortraits[8] DISC_INIT(gTownPortraits, SPRITE);
/* No C reads it. */
s32 D_800E4904[8] DISC_INIT(D_800E4904, UNKNOWN);
/* The picture of each wager opponent. The bytes are those of a part of
   D_80051E94 of the exe. */
s32 gWagerOpponentFiles[10] DISC_INIT(gWagerOpponentFiles, SPRITE);
/* The names of the wager opponents. */
GlyphS gWagerOpponentNames[10][WAGER_NAME_LEN] DISC_INIT(gWagerOpponentNames, NAMES);
/* The x offset of each of these names. */
u16 gWagerNameOffsets[10][2] DISC_INIT(gWagerNameOffsets, LAYOUT);
void (*gSmSceneFuncs[20])(void) DISC_INIT(gSmSceneFuncs, FUNCTIONS);
/* The values of each wager opponent (Wager_PickOpponents). */
u8 gWagerSpeciesTypes[10][4] DISC_INIT(gWagerSpeciesTypes, STATS);
RECT D_800E4A8C[11] DISC_INIT(D_800E4A8C, SPRITE);
/* The attribute and the color of each box. */
s32 D_800E4AE4[6][4] DISC_INIT(D_800E4AE4, COLOR);
/* The place of each digit in the texture: 0 is u, and 2 is v. */
u8 gDigitRects[10][4] DISC_INIT(gDigitRects, SPRITE);
s16 gTownLabelSprites[8][6] DISC_INIT(gTownLabelSprites, LAYOUT);
s16 gTownMarkPos[8][2] DISC_INIT(gTownMarkPos, LAYOUT);
s32 gTownNextMasks[8][2] DISC_INIT(gTownNextMasks, INPUT);
s32 gTownPrevMasks[8][2] DISC_INIT(gTownPrevMasks, INPUT);
s32 gTownPlacePos[9][3] DISC_INIT(gTownPlacePos, SPRITE);
#ifndef VERSION_JP
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
RECT D_800E4DB0[3] DISC_INIT(D_800E4DB0, SPRITE);
#endif
GlyphS D_800E4DC8[6][RANK_TITLE_LEN] DISC_INIT(D_800E4DC8, TEXT);
#ifndef VERSION_JP
GlyphS D_800E4E58[4][4] DISC_INIT(D_800E4E58, TEXT);
#endif
GlyphS D_800E4E78[BY_DISC(8, 4)] DISC_INIT(D_800E4E78, TEXT);
u8 gHomeMenuRects[7][4] DISC_INIT(gHomeMenuRects, SPRITE);
Glyph D_800E4EA4[BY_DISC(40, 24)] DISC_INIT(D_800E4EA4, TEXT);
/* The number of weapons of each class. */
s32 gWeaponGroupSizes[3] DISC_INIT(gWeaponGroupSizes, STATS);
u8 D_800E4F00[3][2] DISC_INIT(D_800E4F00, SPRITE);
GlyphS D_800E4F08[12] DISC_INIT(D_800E4F08, TEXT);
/* The first weapon of each class. */
s32 gWeaponGroupStarts[3] DISC_INIT(gWeaponGroupStarts, STATS);
/* The number of reflectors of each class. */
s32 gReflectorGroupSizes[3] DISC_INIT(gReflectorGroupSizes, STATS);
/* The first reflector of each class. */
s32 gReflectorGroupStarts[3] DISC_INIT(gReflectorGroupStarts, STATS);

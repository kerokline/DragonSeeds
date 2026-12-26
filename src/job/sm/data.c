/* The names and the values of the gear and of the dragons, and the tables of
   the town and of its panels, JOB/SM.X: .data US 0x800DD968-0x800E4F44, JP
   0x800DA974-0x800E093C. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data.h"
#include "disc_data.h"

/* The three frames of the memory card icon. The bytes are those of
   D_800AA324 of JOB/VM.X. */
IconTim gSaveIcons[3] DISC_INIT(gSaveIcons, SPRITE);
/* The names and the values of the gear. The shops have two more copies of
   the five tables. The bytes are those of the tables of JOB/VM.X. */
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
/* The grids of the name entry. JP has one for each page. */
GlyphS gNameGrids[NAME_GRIDS][9][10] DISC_INIT(gNameGrids, TEXT);
/* The grid of each page. On US the three pages have the same grid. */
GlyphS (*gNameGridPages[3])[10] DISC_INIT(gNameGridPages, LAYOUT);
/* The character of each cell: 3 pages of 9 rows of 10. */
const char *gNameCellChars[270] DISC_INIT(gNameCellChars, STRING);
/* The names of the pages. */
GlyphS gNamePageLabels[NAME_PAGE_ROWS][4] DISC_INIT(gNamePageLabels, TEXT);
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
GlyphS gDateUnits[4] DISC_INIT(gDateUnits, TEXT);
#endif
GlyphS gStatusLabels[6][STAT_LABEL_LEN] DISC_INIT(gStatusLabels, TEXT);
#ifdef VERSION_JP
GlyphS gStatusUnits[2] DISC_INIT(gStatusUnits, TEXT);
GlyphS gStatusUnitsRest[4] DISC_INIT(gStatusUnitsRest, TEXT);
#endif
GlyphS gStatusHeadLabels[4][RANK_LABEL_LEN] DISC_INIT(gStatusHeadLabels, TEXT);
GlyphS gStatusHeadUnits[4] DISC_INIT(gStatusHeadUnits, TEXT);
GlyphS gGearLabels[8][GEAR_LABEL_LEN] DISC_INIT(gGearLabels, TEXT);
/* The unit after each number of the gear panel. */
GlyphS gGearUnits[8] DISC_INIT(gGearUnits, TEXT);
/* The place of each number of the attribute panel. */
DrawPos gStatusNumberPos[5] DISC_INIT(gStatusNumberPos, LAYOUT);
/* The number of days of each month. */
s16 gMonthDays[12] DISC_INIT(gMonthDays, STATS);
const char *gSaveNameDigits[16] DISC_INIT(gSaveNameDigits, STRING);
/* The next three tables have one word for each place of the town. */
/* The background picture (Tim_LoadBackground). */
s32 gTownBackgrounds[8] DISC_INIT(gTownBackgrounds, SPRITE);
/* The portrait (Portrait_Load). */
s32 gTownPortraits[8] DISC_INIT(gTownPortraits, SPRITE);
/* No C reads it. */
s32 D_800E4904[8] DISC_INIT(D_800E4904, UNKNOWN);
/* The picture of each wager opponent. The bytes are those of a part of
   gSeBankVabIds of the exe. */
s32 gWagerOpponentFiles[10] DISC_INIT(gWagerOpponentFiles, SPRITE);
/* The names of the wager opponents. */
GlyphS gWagerOpponentNames[10][WAGER_NAME_LEN] DISC_INIT(gWagerOpponentNames, NAMES);
/* The x offset of each of these names. */
u16 gWagerNameOffsets[10][2] DISC_INIT(gWagerNameOffsets, LAYOUT);
void (*gSmSceneFuncs[20])(void) DISC_INIT(gSmSceneFuncs, FUNCTIONS);
/* The values of each wager opponent (Wager_PickOpponents). */
u8 gWagerSpeciesTypes[10][4] DISC_INIT(gWagerSpeciesTypes, STATS);
RECT gTownPictureRects[11] DISC_INIT(gTownPictureRects, SPRITE);
/* The attribute and the color of each box. */
s32 gTownLightColors[6][4] DISC_INIT(gTownLightColors, COLOR);
/* The place of each digit in the texture: 0 is u, and 2 is v. */
u8 gDigitRects[10][4] DISC_INIT(gDigitRects, SPRITE);
s16 gTownLabelSprites[8][6] DISC_INIT(gTownLabelSprites, LAYOUT);
s16 gTownMarkPos[8][2] DISC_INIT(gTownMarkPos, LAYOUT);
s32 gTownNextMasks[8][2] DISC_INIT(gTownNextMasks, INPUT);
s32 gTownPrevMasks[8][2] DISC_INIT(gTownPrevMasks, INPUT);
s32 gTownPlacePos[9][3] DISC_INIT(gTownPlacePos, SPRITE);
#ifndef VERSION_JP
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
RECT gHomePictureRects[3] DISC_INIT(gHomePictureRects, SPRITE);
#endif
GlyphS gRankTitles[6][RANK_TITLE_LEN] DISC_INIT(gRankTitles, TEXT);
#ifndef VERSION_JP
GlyphS gRecordLabels[4][4] DISC_INIT(gRecordLabels, TEXT);
#endif
GlyphS gGearNoneText[BY_DISC(8, 4)] DISC_INIT(gGearNoneText, TEXT);
u8 gHomeMenuRects[7][4] DISC_INIT(gHomeMenuRects, SPRITE);
Glyph gStorageSellText[BY_DISC(40, 24)] DISC_INIT(gStorageSellText, TEXT);
/* The number of weapons of each class. */
s32 gWeaponGroupSizes[3] DISC_INIT(gWeaponGroupSizes, STATS);
u8 gStorageGroupUv[3][2] DISC_INIT(gStorageGroupUv, SPRITE);
GlyphS gStorageGlyphs[12] DISC_INIT(gStorageGlyphs, TEXT);
/* The first weapon of each class. */
s32 gWeaponGroupStarts[3] DISC_INIT(gWeaponGroupStarts, STATS);
/* The number of reflectors of each class. */
s32 gReflectorGroupSizes[3] DISC_INIT(gReflectorGroupSizes, STATS);
/* The first reflector of each class. */
s32 gReflectorGroupStarts[3] DISC_INIT(gReflectorGroupStarts, STATS);

/* The data of JOB/VM.X: US 0x800A86FC-0x800AB31C, JP 0x800A6AC0-0x800A8BD4, and
   the file name at the start of the image. The strings of the card panels are
   in data_load.c and data_save.c, because C jump tables are between them. The
   values come from the disc (docs/native-data.md). The order of the objects is
   their order in the image. */
#include "vm.h"

#define DISC_DATA "job/vm/data.h"
#include "disc_data.h"

DISC_CONST u8 D_8009D718[10] DISC_INIT(D_8009D718, FILES);
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
GlyphS gWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gWeaponNames, NAMES);
GlyphS gReflectorNames[78][GEAR_NAME_LEN] DISC_INIT(gReflectorNames, NAMES);
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
GlyphS gSpeciesNames[30][SPECIES_NAME_LEN] DISC_INIT(gSpeciesNames, NAMES);
IconTim D_800AA324[3] DISC_INIT(D_800AA324, SPRITE);
DigitUv gDigitUv[10] DISC_INIT(gDigitUv, SPRITE);
#ifdef VERSION_JP
GlyphS gMonthNames[4] DISC_INIT(gMonthNames, NAMES);
#else
GlyphS gMonthNames[12][9] DISC_INIT(gMonthNames, NAMES);
#endif
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
#ifndef VERSION_JP
NamePlace gSpeciesNamePlaces[30] DISC_INIT(gSpeciesNamePlaces, LAYOUT);
#endif
void (*gDuelSteps[5])(void) DISC_INIT(gDuelSteps, FUNCTIONS);
s16 D_800AA738[2][4] DISC_INIT(D_800AA738, SPRITE);
MenuButton gMenuButtons[10] DISC_INIT(gMenuButtons, LAYOUT);
Rect16 gPictureRects[7] DISC_INIT(gPictureRects, SPRITE);
GlyphS D_800AA820[3][HEAD_LEN] DISC_INIT(D_800AA820, TEXT);
GlyphS D_800AA8B0[3][HEAD_LEN] DISC_INIT(D_800AA8B0, TEXT);
GlyphS D_800AA940[4] DISC_INIT(D_800AA940, TEXT);
GlyphS D_800AA948[3][HEAD_LEN] DISC_INIT(D_800AA948, TEXT);
GlyphS D_800AA9D8[2][PANEL_LEN] DISC_INIT(D_800AA9D8, TEXT);
GlyphS D_800AAA18[2][PANEL_LEN] DISC_INIT(D_800AAA18, TEXT);
GlyphS D_800AAA58[2][PANEL_LEN] DISC_INIT(D_800AAA58, TEXT);
GlyphS D_800AAA98[2][PANEL_LEN] DISC_INIT(D_800AAA98, TEXT);
GlyphS D_800AAAD8[4][PANEL_LEN] DISC_INIT(D_800AAAD8, TEXT);
GlyphS D_800AAB58[2][PANEL_SHORT_LEN] DISC_INIT(D_800AAB58, TEXT);
GlyphS D_800AAB98[2][PANEL_SHORT_LEN] DISC_INIT(D_800AAB98, TEXT);
GlyphS D_800AABD8[2][PANEL_SHORT_LEN] DISC_INIT(D_800AABD8, TEXT);
GlyphS D_800AAC18[2][PANEL_LEN] DISC_INIT(D_800AAC18, TEXT);
GlyphS D_800AAC58[CARD_POOR_ROWS][PANEL_LEN] DISC_INIT(D_800AAC58, TEXT);
GlyphS D_800AAC98[2][PANEL_SHORT_LEN] DISC_INIT(D_800AAC98, TEXT);
GlyphS D_800AACD8[4][PANEL_LEN] DISC_INIT(D_800AACD8, TEXT);
GlyphS D_800AAD58[2][PANEL_LEN] DISC_INIT(D_800AAD58, TEXT);
GlyphS D_800AAD98[2][HEAD_WAGER_LEN] DISC_INIT(D_800AAD98, TEXT);
GlyphS D_800AADD8[WAGER_EMPTY_LEN] DISC_INIT(D_800AADD8, TEXT);
GlyphS D_800AADF8[WAGER_EMPTY_LEN] DISC_INIT(D_800AADF8, TEXT);
GlyphS D_800AAE18[WAGER_EMPTY_LEN] DISC_INIT(D_800AAE18, TEXT);
GlyphS D_800AAE38[5][WAGER_LABEL_LEN] DISC_INIT(D_800AAE38, TEXT);
s16 gDuelLabelX[5] DISC_INIT(gDuelLabelX, LAYOUT);
GlyphS D_800AAEA0[3] DISC_INIT(D_800AAEA0, TEXT);
GlyphS D_800AAEA8[WAGER_END_LEN] DISC_INIT(D_800AAEA8, TEXT);
GlyphS D_800AAEBC[PANEL_LEN] DISC_INIT(D_800AAEBC, TEXT);
GlyphS D_800AAEDC[SKILL_NONE_ROWS][PANEL_LEN] DISC_INIT(D_800AAEDC, TEXT);
GlyphS D_800AAEFC[PANEL_LEN] DISC_INIT(D_800AAEFC, TEXT);
s32 gWeaponGroupSizes[3] DISC_INIT(gWeaponGroupSizes, STATS);
s32 gReflectorGroupSizes[3] DISC_INIT(gReflectorGroupSizes, STATS);
s32 gWeaponGroupStarts[3] DISC_INIT(gWeaponGroupStarts, STATS);
s32 gReflectorGroupStarts[3] DISC_INIT(gReflectorGroupStarts, STATS);
GlyphS D_800AAF4C[3][HEAD_RESULT_LEN] DISC_INIT(D_800AAF4C, TEXT);
GlyphS D_800AAFDC[3][HEAD_RESULT_LEN] DISC_INIT(D_800AAFDC, TEXT);
GlyphS D_800AB06C[2][PANEL_LEN] DISC_INIT(D_800AB06C, TEXT);
GlyphS D_800AB0AC[2][PANEL_LEN] DISC_INIT(D_800AB0AC, TEXT);
GlyphS D_800AB0EC[2][PANEL_LEN] DISC_INIT(D_800AB0EC, TEXT);
u8 gMenuFramePalettes[14] DISC_INIT(gMenuFramePalettes, ANIMATION);
/* Type not known: no C reads it. */
u8 D_800AB13C[4] DISC_INIT(D_800AB13C, UNKNOWN);
ModeStep gVmSubStep DISC_INIT(gVmSubStep, STATE);
/* Type not known: no C reads it. */
u8 D_800AB14C[0x14] DISC_INIT(D_800AB14C, UNKNOWN);
#ifndef VERSION_JP
s32 gCardPanelFlags[2] DISC_INIT(gCardPanelFlags, STATE);
#endif
s32 gCardBothReady[1] DISC_INIT(gCardBothReady, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800AB16C[12] DISC_INIT(D_800AB16C, UNKNOWN);
#else
u8 D_800AB16C[4] DISC_INIT(D_800AB16C, UNKNOWN);
#endif
ListCursor gCardListCursors[2] DISC_INIT(gCardListCursors, STATE);
s32 D_800AB190[2] DISC_INIT(D_800AB190, STATE);
s32 gMenuFrameTimer DISC_INIT(gMenuFrameTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800AB19C[4] DISC_INIT(D_800AB19C, UNKNOWN);
s32 gPanelQuitFlags[2] DISC_INIT(gPanelQuitFlags, STATE);
/* Type not known: no C reads it. */
u8 D_800AB1A8[8] DISC_INIT(D_800AB1A8, UNKNOWN);
s32 gDuelCursors[2][16] DISC_INIT(gDuelCursors, STATE);
s32 gDuelWinner DISC_INIT(gDuelWinner, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8AE4_jp[4] DISC_INIT(D_800A8AE4_jp, UNKNOWN);
#endif
void (*D_800AB234)(void) DISC_INIT(D_800AB234, STATE);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A8AEC_jp[4] DISC_INIT(D_800A8AEC_jp, UNKNOWN);
#endif
DuelWager gDuelWagers[2] DISC_INIT(gDuelWagers, STATE);
s32 gDuelLoserBroke DISC_INIT(gDuelLoserBroke, STATE);
/* Type not known: no C reads it. */
u8 D_800AB28C[4] DISC_INIT(D_800AB28C, UNKNOWN);
CardPanel gCardPanels[2] DISC_INIT(gCardPanels, STATE);
s32 D_800AB2E0[10] DISC_INIT(D_800AB2E0, STATE);
/* Type not known: no C reads it. */
u8 D_800AB308[0x14] DISC_INIT(D_800AB308, UNKNOWN);

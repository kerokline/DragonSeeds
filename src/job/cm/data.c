/* The data of JOB/CM.X: US 0x800A1B00-0x800A8544, JP 0x8009FE18-0x800A51D4, and
   the file name at the start of the image. The other strings are in
   data_level.c and data_slot.c, because C jump tables are between them. The
   values come from the disc (docs/native-data.md). The order of the objects is
   their order in the image. */
#include "cm.h"

#define DISC_DATA "job/cm/data.h"
#include "disc_data.h"

DISC_CONST u8 D_8009D718[10] DISC_INIT(D_8009D718, FILES);
GlyphS gTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gTypeNames, NAMES);
/* No C of CM reads it. The bytes are those of gWeaponNames of JOB/VM.X. */
GlyphS D_800A1B38[100][GEAR_NAME_LEN] DISC_INIT(D_800A1B38, NAMES);
/* No C of CM reads it. The bytes are those of gReflectorNames of JOB/VM.X. */
GlyphS D_800A2498[78][GEAR_NAME_LEN] DISC_INIT(D_800A2498, NAMES);
WeaponStats gWeaponStats[101] DISC_INIT(gWeaponStats, STATS);
ReflectorStats gReflectorStats[79] DISC_INIT(gReflectorStats, STATS);
GlyphS gSpeciesNames[30][SPECIES_NAME_LEN] DISC_INIT(gSpeciesNames, NAMES);
s32 gRosterProductIds[32] DISC_INIT(gRosterProductIds, STATS);
GlyphS gRosterNames[ROSTER_LEN][ROSTER_NAME_LEN] DISC_INIT(gRosterNames, NAMES);
RosterForm gRosterForms[ROSTER_LEN] DISC_INIT(gRosterForms, STATS);
RosterStats gRosterStats[ROSTER_LEN] DISC_INIT(gRosterStats, STATS);
s16 D_800A8028[2][4] DISC_INIT(D_800A8028, SPRITE);
GlyphS D_800A8038[7][STAT_NAME_LEN] DISC_INIT(D_800A8038, TEXT);
GlyphS D_800A80A8[3] DISC_INIT(D_800A80A8, TEXT);
GlyphS D_800A80B0[PANEL_HEAD_LEN] DISC_INIT(D_800A80B0, TEXT);
GlyphS D_800A80D0[ROUND_TITLE_LEN] DISC_INIT(D_800A80D0, TEXT);
GlyphS D_800A80FC[3][PANEL_MENU_LEN] DISC_INIT(D_800A80FC, TEXT);
MenuButton gMenuButtons[10] DISC_INIT(gMenuButtons, LAYOUT);
u8 gModelForms[12][6] DISC_INIT(gModelForms, MODEL);
#ifndef VERSION_JP
NamePlace gSpeciesNamePlaces[30] DISC_INIT(gSpeciesNamePlaces, LAYOUT);
#endif
void (*gTeamSteps[4])(void) DISC_INIT(gTeamSteps, FUNCTIONS);
Rect16 gPictureRects[7] DISC_INIT(gPictureRects, SPRITE);
GlyphS D_800A8304[3][SETUP_LEN] DISC_INIT(D_800A8304, TEXT);
GlyphS D_800A8394[4] DISC_INIT(D_800A8394, TEXT);
GlyphS D_800A839C[PANEL_END_LEN] DISC_INIT(D_800A839C, TEXT);
GlyphS D_800A83BC[PANEL_END_LEN] DISC_INIT(D_800A83BC, TEXT);
/* Team_Round takes one of these at random for gBattleSetup.unk6. */
u8 D_800A83DC[3] DISC_INIT(D_800A83DC, UNKNOWN);
u8 gMenuFramePalettes[14] DISC_INIT(gMenuFramePalettes, ANIMATION);
DigitUv gDigitUv[10] DISC_INIT(gDigitUv, SPRITE);
s32 gWeaponGroupStarts[3] DISC_INIT(gWeaponGroupStarts, STATS);
s32 gReflectorGroupStarts[3] DISC_INIT(gReflectorGroupStarts, STATS);
#ifdef VERSION_JP
/* Type not known: no C reads it. */
u8 D_800A50BC_jp[4] DISC_INIT(D_800A50BC_jp, UNKNOWN);
#endif
s32 gTeamWinner DISC_INIT(gTeamWinner, STATE);
/* Type not known: no C reads it. */
u8 D_800A8434[4] DISC_INIT(D_800A8434, UNKNOWN);
s32 gPanelQuitFlags[2] DISC_INIT(gPanelQuitFlags, STATE);
s32 gTeamIds[2][3] DISC_INIT(gTeamIds, STATE);
s32 gMenuFrameTimer DISC_INIT(gMenuFrameTimer, STATE);
/* Type not known: no C reads it. */
u8 D_800A845C[4] DISC_INIT(D_800A845C, UNKNOWN);
Line D_800A8460[2] DISC_INIT(D_800A8460, STATE);
ModeStep D_800A8480 DISC_INIT(D_800A8480, STATE);
/* Type not known: no C reads it. */
u8 D_800A8488[8] DISC_INIT(D_800A8488, UNKNOWN);
s32 gCardPollStep DISC_INIT(gCardPollStep, STATE);
/* Type not known: no C reads it. */
u8 D_800A8494[4] DISC_INIT(D_800A8494, UNKNOWN);
CarryHp gTeamCarryHp[2] DISC_INIT(gTeamCarryHp, STATE);
TeamPanel gTeamPanels[2] DISC_INIT(gTeamPanels, STATE);
CardPoll gCardPoll DISC_INIT(gCardPoll, STATE);
/* Type not known: no C reads it. */
u8 D_800A8514[4] DISC_INIT(D_800A8514, UNKNOWN);
s32 D_800A8518[10] DISC_INIT(D_800A8518, STATE);
void (*D_800A8540)(void) DISC_INIT(D_800A8540, STATE);

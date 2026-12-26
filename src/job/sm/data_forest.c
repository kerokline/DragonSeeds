/* The forest, JOB/SM.X: .rodata US 0x8009DE64-0x8009DE80, JP
   0x8009C4DC-0x8009C4F8; .data US 0x800F1390-0x800F37BC, JP
   0x800EA604-0x800EC0F4. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_forest.h"
#include "disc_data.h"

DISC_CONST char gGearWeaponLevelFormat[6] DISC_INIT(gGearWeaponLevelFormat, STRING);
DISC_CONST char gGearReflectorLevelFormat[6] DISC_INIT(gGearReflectorLevelFormat, STRING);
DISC_CONST char gForestPicturesFile[12] DISC_INIT(gForestPicturesFile, FILES);

GlyphS D_800F1390[BY_DISC(7, 22)][DLG_COLS] DISC_INIT(D_800F1390, TEXT);
GlyphS D_800F149C[4][DLG_COLS] DISC_INIT(D_800F149C, TEXT);
GlyphS D_800F1534[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_800F1534, TEXT);
GlyphS D_800F16B0[7][DLG_COLS] DISC_INIT(D_800F16B0, TEXT);
GlyphS D_800F17BC[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_800F17BC, TEXT);
GlyphS *gForestGreetTexts[5] DISC_INIT(gForestGreetTexts, TEXT);
GlyphS gForestReleaseText[BY_DISC(16, 10)][DLG_COLS] DISC_INIT(gForestReleaseText, TEXT);
GlyphS gForestReleasedText[4][DLG_COLS] DISC_INIT(gForestReleasedText, TEXT);
GlyphS gForestReleaseCancelText[4][DLG_COLS] DISC_INIT(gForestReleaseCancelText, TEXT);
GlyphS gForestLeaveText[4][DLG_COLS] DISC_INIT(gForestLeaveText, TEXT);
GlyphS gForestTopicText[BY_DISC(3, 4)][DLG_COLS] DISC_INIT(gForestTopicText, TEXT);
GlyphS D_800F1DE8[BY_DISC(58, 52)][DLG_COLS] DISC_INIT(D_800F1DE8, TEXT);
GlyphS D_800F2684[22][DLG_COLS] DISC_INIT(D_800F2684, TEXT);
GlyphS D_800F29C8[BY_DISC(31, 28)][DLG_COLS] DISC_INIT(D_800F29C8, TEXT);
GlyphS D_800F2E64[BY_DISC(25, 22)][DLG_COLS] DISC_INIT(D_800F2E64, TEXT);
GlyphS *gForestTopicTexts[4] DISC_INIT(gForestTopicTexts, TEXT);
GlyphS gForestWildIntroText[4][DLG_COLS] DISC_INIT(gForestWildIntroText, TEXT);
GlyphS gForestWildPickText[4][DLG_COLS] DISC_INIT(gForestWildPickText, TEXT);
GlyphS gForestWildConfirmText[4][DLG_COLS] DISC_INIT(gForestWildConfirmText, TEXT);
GlyphS gForestWildCaughtText[BY_DISC(7, 10)][DLG_COLS] DISC_INIT(gForestWildCaughtText, TEXT);
/* The items of the menus of the forest (Menu_DrawList). */
u8 gForestMenuUv0[4][4] DISC_INIT(gForestMenuUv0, SPRITE);
u8 gForestMenuUv1[3][4] DISC_INIT(gForestMenuUv1, SPRITE);
u8 gForestMenuUv2[3][4] DISC_INIT(gForestMenuUv2, SPRITE);
u8 gForestMenuUv3[2][4] DISC_INIT(gForestMenuUv3, SPRITE);
/* The items of each menu. */
u8 (*gForestMenuLists[4])[4] DISC_INIT(gForestMenuLists, SPRITE);
/* The number of items of each menu. */
s32 gForestMenuCounts[4] DISC_INIT(gForestMenuCounts, STATS);
/* The step that each item starts. */
s32 gForestMenuActions[4][4] DISC_INIT(gForestMenuActions, MODE);
u8 gForestTopicMenuUv[4][4] DISC_INIT(gForestTopicMenuUv, SPRITE);
GlyphS D_800F35A0[BY_DISC(10, 31)][DLG_COLS] DISC_INIT(D_800F35A0, TEXT);
GlyphS D_800F371C[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(D_800F371C, TEXT);
GlyphS *gForestDepartedTexts[2] DISC_INIT(gForestDepartedTexts, TEXT);

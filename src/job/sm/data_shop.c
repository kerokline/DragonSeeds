/* The weapon shop, JOB/SM.X: .rodata US 0x8009E0DC-0x8009E0E4, JP
   0x8009C74C-0x8009C754; .data US 0x800F6DF4-0x800FB584, JP
   0x800EE1AC-0x800F0EB4. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_shop.h"
#include "disc_data.h"

/* The first picture of each kind of weapon. gShopWeaponStock gives the rest of the
   number. */
DISC_CONST u8 gShopWeaponPicBase[4] DISC_INIT(gShopWeaponPicBase, SPRITE);
/* The same for the reflectors, with gShopReflectorStock. */
DISC_CONST u8 gShopReflectorPicBase[4] DISC_INIT(gShopReflectorPicBase, SPRITE);

/* The names and the values of the gear again, for the weapon shop. The bytes
   are those of gTypeNames and of the tables after it. */
GlyphS gShopTypeNames[4][TYPE_NAME_LEN] DISC_INIT(gShopTypeNames, NAMES);
GlyphS gShopWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gShopWeaponNames, NAMES);
GlyphS gShopReflectorNames[78][GEAR_NAME_LEN]
    DISC_INIT(gShopReflectorNames, NAMES);
WeaponStats gShopWeaponStats[101] DISC_INIT(gShopWeaponStats, STATS);
ReflectorStats gShopReflectorStats[79] DISC_INIT(gShopReflectorStats, STATS);
u8 gWeaponShopSale DISC_INIT(gWeaponShopSale, STATE);
u8 gShopGearKind DISC_INIT(gShopGearKind, STATE);
/* The gear that the shop sells: one row for each class. WeaponShop_Init
   writes the last cells. */
u8 gShopWeaponStock[3][8] DISC_INIT(gShopWeaponStock, STATE);
u8 gShopReflectorStock[3][8] DISC_INIT(gShopReflectorStock, STATE);
GlyphS gShopWeaponLabels[3][34] DISC_INIT(gShopWeaponLabels, TEXT);
GlyphS gShopReflectorLabels[3][GEAR_LINE_LEN] DISC_INIT(gShopReflectorLabels, TEXT);
/* The first weapon and the first reflector of each class. */
u8 gShopRowStarts[2][3] DISC_INIT(gShopRowStarts, STATS);
u8 gEndingStep DISC_INIT(gEndingStep, STATE);
/* The lines of the ending: the file number and the picture number of each
   one (Ending_ScrollText). */
s16 gEndingStrips1[12][2] DISC_INIT(gEndingStrips1, SPRITE);
s16 gEndingStrips2[13][2] DISC_INIT(gEndingStrips2, SPRITE);
void (*gWeaponShopSteps[10])(void) DISC_INIT(gWeaponShopSteps, FUNCTIONS);
/* The items of a menu, and their size (Shop_DrawMenu). */
u8 gWeaponMenuRects[4][4] DISC_INIT(gWeaponMenuRects, SPRITE);
u8 gWeaponKindRects[4][4] DISC_INIT(gWeaponKindRects, SPRITE);
GlyphS gWeaponFirstText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gWeaponFirstText, TEXT);
GlyphS gWeaponFirstNoDragonText[13][DLG_COLS] DISC_INIT(gWeaponFirstNoDragonText, TEXT);
GlyphS gWeaponFirstDragonText[7][DLG_COLS] DISC_INIT(gWeaponFirstDragonText, TEXT);
GlyphS gWeaponGreetBrowseText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponGreetBrowseText, TEXT);
GlyphS D_800F8F58[4][DLG_COLS] DISC_INIT(D_800F8F58, TEXT);
GlyphS D_800F8FF0[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800F8FF0, TEXT);
GlyphS D_800F90FC[4][DLG_COLS] DISC_INIT(D_800F90FC, TEXT);
GlyphS D_800F9194[4][DLG_COLS] DISC_INIT(D_800F9194, TEXT);
GlyphS D_800F922C[4][DLG_COLS] DISC_INIT(D_800F922C, TEXT);
GlyphS gWeaponGreetFinestText[BY_DISC(13, 7)][DLG_COLS] DISC_INIT(gWeaponGreetFinestText, TEXT);
GlyphS D_800F94B4[7][DLG_COLS] DISC_INIT(D_800F94B4, TEXT);
GlyphS gWeaponGreetOftenText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gWeaponGreetOftenText, TEXT);
GlyphS D_800F973C[4][DLG_COLS] DISC_INIT(D_800F973C, TEXT);
GlyphS *gWeaponGreetTexts[10] DISC_INIT(gWeaponGreetTexts, TEXT);
GlyphS gWeaponNoDragonText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gWeaponNoDragonText, TEXT);
GlyphS D_800F9978[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800F9978, TEXT);
GlyphS gWeaponTitleAutographText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gWeaponTitleAutographText, TEXT);
GlyphS D_800F9C00[BY_DISC(16, 7)][DLG_COLS] DISC_INIT(D_800F9C00, TEXT);
GlyphS *gWeaponTitleTexts[3] DISC_INIT(gWeaponTitleTexts, TEXT);
GlyphS gWeaponMenuText[4][DLG_COLS] DISC_INIT(gWeaponMenuText, TEXT);
GlyphS gWeaponNoMoneyText[4][DLG_COLS] DISC_INIT(gWeaponNoMoneyText, TEXT);
GlyphS gWeaponBrowseText[4][DLG_COLS] DISC_INIT(gWeaponBrowseText, TEXT);
GlyphS gWeaponBuyText[4][DLG_COLS] DISC_INIT(gWeaponBuyText, TEXT);
GlyphS gWeaponEquipText[4][DLG_COLS] DISC_INIT(gWeaponEquipText, TEXT);
GlyphS gWeaponOldGearText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gWeaponOldGearText, TEXT);
GlyphS gWeaponSentHomeText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponSentHomeText, TEXT);
GlyphS gWeaponStorageFullText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponStorageFullText, TEXT);
GlyphS gWeaponCannotEquipText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponCannotEquipText, TEXT);
GlyphS gWeaponExplainText[4][DLG_COLS] DISC_INIT(gWeaponExplainText, TEXT);
GlyphS D_800FA69C[BY_DISC(28, 31)][DLG_COLS] DISC_INIT(D_800FA69C, TEXT);
GlyphS D_800FAAC4[BY_DISC(34, 25)][DLG_COLS] DISC_INIT(D_800FAAC4, TEXT);
GlyphS *gWeaponExplainTexts[2] DISC_INIT(gWeaponExplainTexts, TEXT);
GlyphS D_800FAFD8[4][DLG_COLS] DISC_INIT(D_800FAFD8, TEXT);
GlyphS D_800FB070[4][DLG_COLS] DISC_INIT(D_800FB070, TEXT);
GlyphS gWeaponLeaveCareText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponLeaveCareText, TEXT);
GlyphS gWeaponLeavePairText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponLeavePairText, TEXT);
GlyphS D_800FB320[7][DLG_COLS] DISC_INIT(D_800FB320, TEXT);
GlyphS gWeaponPoorLeaveText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gWeaponPoorLeaveText, TEXT);
GlyphS *gWeaponLeaveTexts[5] DISC_INIT(gWeaponLeaveTexts, TEXT);
/* The names of the types again, for the junk shop. No C reads them. */
GlyphS D_800FB54C[4][TYPE_NAME_LEN] DISC_INIT(D_800FB54C, NAMES);

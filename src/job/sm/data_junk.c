/* The junk shop, JOB/SM.X: .rodata US 0x8009E0E4-0x8009E0EF, JP
   0x8009C75C-0x8009C767; .data US 0x800FB584-0x80100BD0, JP
   0x800F0EB4-0x800F4A50. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_junk.h"
#include "disc_data.h"

DISC_CONST char gEndingPicturesFile[11] DISC_INIT(gEndingPicturesFile, FILES);

/* The names and the values of the gear again, for the junk shop. */
GlyphS gJunkWeaponNames[100][GEAR_NAME_LEN] DISC_INIT(gJunkWeaponNames, NAMES);
GlyphS gJunkReflectorNames[78][GEAR_NAME_LEN]
    DISC_INIT(gJunkReflectorNames, NAMES);
WeaponStats gJunkWeaponStats[101] DISC_INIT(gJunkWeaponStats, STATS);
ReflectorStats gJunkReflectorStats[79] DISC_INIT(gJunkReflectorStats, STATS);
u8 gJunkItemsLeft DISC_INIT(gJunkItemsLeft, STATE);
GlyphS gJunkItemNames[10][JUNK_NAME_LEN] DISC_INIT(gJunkItemNames, NAMES);
s16 gJunkItemPrices[10] DISC_INIT(gJunkItemPrices, STATS);
void (*gJunkShopSteps[12])(void) DISC_INIT(gJunkShopSteps, FUNCTIONS);
/* The items of a menu, and their size (Shop_DrawMenu). */
u8 gJunkMenuRects[4][4] DISC_INIT(gJunkMenuRects, SPRITE);
GlyphS gJunkFirstText[22][DLG_COLS] DISC_INIT(gJunkFirstText, TEXT);
GlyphS D_800FD308[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_800FD308, TEXT);
GlyphS D_800FD484[7][DLG_COLS] DISC_INIT(D_800FD484, TEXT);
GlyphS D_800FD590[4][DLG_COLS] DISC_INIT(D_800FD590, TEXT);
GlyphS gJunkClosedNameText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gJunkClosedNameText, TEXT);
GlyphS D_800FD734[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FD734, TEXT);
GlyphS D_800FD840[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(D_800FD840, TEXT);
GlyphS *gJunkClosedTexts[4] DISC_INIT(gJunkClosedTexts, TEXT);
GlyphS gJunkGreetTimingText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gJunkGreetTimingText, TEXT);
GlyphS D_800FD9F4[4][DLG_COLS] DISC_INIT(D_800FD9F4, TEXT);
GlyphS D_800FDA8C[4][DLG_COLS] DISC_INIT(D_800FDA8C, TEXT);
GlyphS D_800FDB24[4][DLG_COLS] DISC_INIT(D_800FDB24, TEXT);
GlyphS gJunkGreetCashText[4][DLG_COLS] DISC_INIT(gJunkGreetCashText, TEXT);
GlyphS gJunkGreetBrowseText[4][DLG_COLS] DISC_INIT(gJunkGreetBrowseText, TEXT);
GlyphS D_800FDCEC[4][DLG_COLS] DISC_INIT(D_800FDCEC, TEXT);
GlyphS *gJunkGreetTexts[7] DISC_INIT(gJunkGreetTexts, TEXT);
GlyphS D_800FDDA0[4][DLG_COLS] DISC_INIT(D_800FDDA0, TEXT);
GlyphS *gJunkSecondTexts[4] DISC_INIT(gJunkSecondTexts, TEXT);
GlyphS gJunkGiftText[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(gJunkGiftText, TEXT);
GlyphS gJunkTitleSmallText[4][DLG_COLS] DISC_INIT(gJunkTitleSmallText, TEXT);
#ifdef VERSION_JP
GlyphS D_800F2D38_jp[4][DLG_COLS] DISC_INIT(D_800F2D38_jp, TEXT);
#endif
GlyphS D_800FDF78[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(D_800FDF78, TEXT);
GlyphS D_800FE010[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_800FE010, TEXT);
GlyphS *gJunkTitleTexts[3] DISC_INIT(gJunkTitleTexts, TEXT);
GlyphS gJunkTrophyFirstText[10][DLG_COLS] DISC_INIT(gJunkTrophyFirstText, TEXT);
GlyphS gJunkTrophyAgainText[4][DLG_COLS] DISC_INIT(gJunkTrophyAgainText, TEXT);
GlyphS gJunkTrophySoldText[4][DLG_COLS] DISC_INIT(gJunkTrophySoldText, TEXT);
GlyphS D_800FE444[4][DLG_COLS] DISC_INIT(D_800FE444, TEXT);
GlyphS D_800FE4DC[4][DLG_COLS] DISC_INIT(D_800FE4DC, TEXT);
GlyphS D_800FE574[BY_DISC(13, 10)][DLG_COLS] DISC_INIT(D_800FE574, TEXT);
GlyphS D_800FE764[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_800FE764, TEXT);
GlyphS gJunkMadeGearText[4][DLG_COLS] DISC_INIT(gJunkMadeGearText, TEXT);
GlyphS gJunkMenuText[4][DLG_COLS] DISC_INIT(gJunkMenuText, TEXT);
GlyphS gJunkNoMoneyText[4][DLG_COLS] DISC_INIT(gJunkNoMoneyText, TEXT);
GlyphS gJunkSoldOutText[4][DLG_COLS] DISC_INIT(gJunkSoldOutText, TEXT);
GlyphS D_800FEB40[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FEB40, TEXT);
GlyphS D_800FEC4C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FEC4C, TEXT);
GlyphS D_800FED58[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FED58, TEXT);
GlyphS D_800FEE64[4][DLG_COLS] DISC_INIT(D_800FEE64, TEXT);
GlyphS D_800FEEFC[4][DLG_COLS] DISC_INIT(D_800FEEFC, TEXT);
GlyphS D_800FEF94[4][DLG_COLS] DISC_INIT(D_800FEF94, TEXT);
GlyphS D_800FF02C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FF02C, TEXT);
GlyphS D_800FF138[4][DLG_COLS] DISC_INIT(D_800FF138, TEXT);
GlyphS D_800FF1D0[4][DLG_COLS] DISC_INIT(D_800FF1D0, TEXT);
GlyphS D_800FF268[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_800FF268, TEXT);
GlyphS *gJunkItemTexts[10] DISC_INIT(gJunkItemTexts, TEXT);
GlyphS D_800FF39C[4][DLG_COLS] DISC_INIT(D_800FF39C, TEXT);
GlyphS D_800FF434[4][DLG_COLS] DISC_INIT(D_800FF434, TEXT);
GlyphS D_800FF4CC[4][DLG_COLS] DISC_INIT(D_800FF4CC, TEXT);
GlyphS D_800FF564[4][DLG_COLS] DISC_INIT(D_800FF564, TEXT);
GlyphS *gJunkBoughtTexts[4] DISC_INIT(gJunkBoughtTexts, TEXT);
GlyphS gJunkStorageFullText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gJunkStorageFullText, TEXT);
GlyphS D_800FF718[4][DLG_COLS] DISC_INIT(D_800FF718, TEXT);
GlyphS D_800FF7B0[4][DLG_COLS] DISC_INIT(D_800FF7B0, TEXT);
GlyphS D_800FF848[4][DLG_COLS] DISC_INIT(D_800FF848, TEXT);
GlyphS D_800FF8E0[4][DLG_COLS] DISC_INIT(D_800FF8E0, TEXT);
GlyphS *gJunkRefusedTexts[4] DISC_INIT(gJunkRefusedTexts, TEXT);
GlyphS gJunkBuyText[4][DLG_COLS] DISC_INIT(gJunkBuyText, TEXT);
GlyphS gJunkEquipText[4][DLG_COLS] DISC_INIT(gJunkEquipText, TEXT);
GlyphS gJunkOldGearText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gJunkOldGearText, TEXT);
GlyphS gJunkCannotEquipText[4][DLG_COLS] DISC_INIT(gJunkCannotEquipText, TEXT);
GlyphS gJunkSentHomeText[4][DLG_COLS] DISC_INIT(gJunkSentHomeText, TEXT);
GlyphS gJunkCannotEquipBuyText[4][DLG_COLS] DISC_INIT(gJunkCannotEquipBuyText, TEXT);
GlyphS gJunkIntroText[BY_DISC(19, 31)][DLG_COLS] DISC_INIT(gJunkIntroText, TEXT);
GlyphS D_80100060[4][DLG_COLS] DISC_INIT(D_80100060, TEXT);
GlyphS D_801000F8[4][DLG_COLS] DISC_INIT(D_801000F8, TEXT);
GlyphS D_80100190[4][DLG_COLS] DISC_INIT(D_80100190, TEXT);
GlyphS D_80100228[4][DLG_COLS] DISC_INIT(D_80100228, TEXT);
GlyphS D_801002C0[4][DLG_COLS] DISC_INIT(D_801002C0, TEXT);
GlyphS *gJunkLeaveTexts[5] DISC_INIT(gJunkLeaveTexts, TEXT);
GlyphS D_8010036C[4][DLG_COLS] DISC_INIT(D_8010036C, TEXT);
GlyphS D_80100404[4][DLG_COLS] DISC_INIT(D_80100404, TEXT);
GlyphS D_8010049C[4][DLG_COLS] DISC_INIT(D_8010049C, TEXT);
GlyphS D_80100534[4][DLG_COLS] DISC_INIT(D_80100534, TEXT);
GlyphS D_801005CC[4][DLG_COLS] DISC_INIT(D_801005CC, TEXT);
GlyphS D_80100664[4][DLG_COLS] DISC_INIT(D_80100664, TEXT);
GlyphS D_801006FC[4][DLG_COLS] DISC_INIT(D_801006FC, TEXT);
GlyphS D_80100794[4][DLG_COLS] DISC_INIT(D_80100794, TEXT);
GlyphS gJunkWeaponEffectText[4][DLG_COLS] DISC_INIT(gJunkWeaponEffectText, TEXT);
GlyphS gJunkReflectorEffectText[4][DLG_COLS] DISC_INIT(gJunkReflectorEffectText, TEXT);
/* The text of each item. JunkShop_BuyItem writes a price into it. */
GlyphS *gJunkEffectTexts[10] DISC_INIT(gJunkEffectTexts, TEXT);
GlyphS gJunkNoGearText[4][DLG_COLS] DISC_INIT(gJunkNoGearText, TEXT);
GlyphS gJunkLimitText[4][DLG_COLS] DISC_INIT(gJunkLimitText, TEXT);
GlyphS gJunkWrongTypeText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gJunkWrongTypeText, TEXT);
GlyphS *gJunkTrophyRefusedTexts[4] DISC_INIT(gJunkTrophyRefusedTexts, TEXT);

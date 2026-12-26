/* The sprites of the first pages of the option menu (OptMenu_Main,
   OptMenu_Surrender and OptMenu_BattleConfig): US 0x800117C0-0x80011A84,
   JP 0x80011728-0x800119BC. The values come from the disc
   (docs/native-data.md). */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_pages.h"
#include "disc_data.h"

DISC_CONST SpriteRect gOptMainRects[OPT_MAIN_ROWS][OPT_MAIN_SPRITES] DISC_INIT(gOptMainRects, SPRITE);
DISC_CONST SpriteRect gOptSurrenderRects[OPT_SURRENDER_SPRITES] DISC_INIT(gOptSurrenderRects, SPRITE);
DISC_CONST SpriteRect gOptBattleRects[OPT_BATTLE_SPRITES] DISC_INIT(gOptBattleRects, SPRITE);
DISC_CONST SpriteRect gOptBattleValueRects[5][6] DISC_INIT(gOptBattleValueRects, SPRITE);

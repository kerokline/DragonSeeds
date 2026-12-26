/* The sprites of the title of the option menu (OptMenu_Run):
   US 0x800116D0-0x800117A8, JP 0x80011668-0x80011728. The values come from the
   disc (docs/native-data.md). */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_menu.h"
#include "disc_data.h"

DISC_CONST SpriteRect gOptMenuRects[OPT_MENU_SPRITES] DISC_INIT(gOptMenuRects, SPRITE);

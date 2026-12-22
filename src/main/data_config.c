/* The sprites of the last pages of the option menu (OptMenu_KeyPickPlayer,
   OptMenu_KeyConfig and OptMenu_SoundConfig): US 0x80011A9C-0x80011C58,
   JP 0x800119BC-0x80011A4C. JP has no key pages. The values come from the disc
   (docs/native-data.md). */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_config.h"
#include "disc_data.h"

#ifdef VERSION_US
DISC_CONST SpriteRect D_80011A9C[8] DISC_INIT(D_80011A9C, SPRITE);
DISC_CONST SpriteRect D_80011AFC[9] DISC_INIT(D_80011AFC, SPRITE);
DISC_CONST SpriteRect D_80011B68[2] DISC_INIT(D_80011B68, SPRITE);
DISC_CONST SpriteRect D_80011B80[2] DISC_INIT(D_80011B80, SPRITE);
#endif
DISC_CONST SpriteRect D_80011B98[OPT_SOUND_SPRITES] DISC_INIT(D_80011B98, SPRITE);
DISC_CONST SpriteRect D_80011C28[2] DISC_INIT(D_80011C28, SPRITE);
DISC_CONST SpriteRect D_80011C40[2] DISC_INIT(D_80011C40, SPRITE);

/* The sprites of the last pages of the option menu (OptMenu_KeyPickPlayer,
   OptMenu_KeyConfig and OptMenu_SoundConfig): US 0x80011A9C-0x80011C58,
   JP 0x800119BC-0x80011A4C. JP has no key pages. The values come from the disc
   (docs/native-data.md). */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_config.h"
#include "disc_data.h"

#ifdef VERSION_US
DISC_CONST SpriteRect gOptKeyPickRects[8] DISC_INIT(gOptKeyPickRects, SPRITE);
DISC_CONST SpriteRect gOptKeyRects[9] DISC_INIT(gOptKeyRects, SPRITE);
DISC_CONST SpriteRect gOptKeyPlayerRects[2] DISC_INIT(gOptKeyPlayerRects, SPRITE);
DISC_CONST SpriteRect gOptKeyLayoutRects[2] DISC_INIT(gOptKeyLayoutRects, SPRITE);
#endif
DISC_CONST SpriteRect gOptSoundRects[OPT_SOUND_SPRITES] DISC_INIT(gOptSoundRects, SPRITE);
DISC_CONST SpriteRect gOptSoundModeRects[2] DISC_INIT(gOptSoundModeRects, SPRITE);
DISC_CONST SpriteRect gOptSoundBarRects[2] DISC_INIT(gOptSoundBarRects, SPRITE);

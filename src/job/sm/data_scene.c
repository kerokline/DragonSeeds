/* The file names of the town scenes, JOB/SM.X: .rodata US
   0x8009D8D4-0x8009D904, JP 0x8009BF74-0x8009BFA4. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_scene.h"
#include "disc_data.h"

DISC_CONST char gWeaponShopPicturesFile[12] DISC_INIT(gWeaponShopPicturesFile, FILES);
DISC_CONST char gJunkShopPicturesFile[12] DISC_INIT(gJunkShopPicturesFile, FILES);
DISC_CONST char gHomePicturesFile[12] DISC_INIT(gHomePicturesFile, FILES);
DISC_CONST char gLabPicturesFile[12] DISC_INIT(gLabPicturesFile, FILES);

/* A file name of the weapon panel, JOB/SM.X: .rodata US
   0x8009D928-0x8009D935, JP 0x8009BFC8-0x8009BFD5. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_weapons.h"
#include "disc_data.h"

DISC_CONST char gWeaponStoragePicturesFile[13] DISC_INIT(gWeaponStoragePicturesFile, FILES);

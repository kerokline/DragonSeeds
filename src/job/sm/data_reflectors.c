/* A file name of the reflector panel, JOB/SM.X: .rodata US
   0x8009D950-0x8009D95D, JP 0x8009BFD8-0x8009BFE5. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_reflectors.h"
#include "disc_data.h"

DISC_CONST char gReflectorStoragePicturesFile[13] DISC_INIT(gReflectorStoragePicturesFile, FILES);

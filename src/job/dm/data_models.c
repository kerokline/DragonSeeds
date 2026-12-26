/* The strings of Debug_ViewModels (JOB/DM.X): US 0x8009D900-0x8009D926, JP
   0x8009BF98-0x8009BFBE. The values come from the disc
   (docs/native-data.md). */
#include "dm.h"

#define DISC_DATA "job/dm/data_models.h"
#include "disc_data.h"

DISC_CONST char gDebugXaIndexFormat[7] DISC_INIT(gDebugXaIndexFormat, STRING);
DISC_CONST char gDebugXaStartFormat[6] DISC_INIT(gDebugXaStartFormat, STRING);
DISC_CONST char gDebugXaPositionFormat[6] DISC_INIT(gDebugXaPositionFormat, STRING);
DISC_CONST char gDebugXaEndFormat[6] DISC_INIT(gDebugXaEndFormat, STRING);
DISC_CONST char gDebugXaDoneFormat[6] DISC_INIT(gDebugXaDoneFormat, STRING);

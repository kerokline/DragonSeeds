/* The strings of the name entry and of the growth, JOB/SM.X: .rodata US
   0x8009E050-0x8009E0C5, JP 0x8009C6C8-0x8009C731. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_growth.h"
#include "disc_data.h"

/* An empty name. NameEntry_Reset copies it. */
DISC_CONST NameString gBlankNameString DISC_INIT(gBlankNameString, STRING);
DISC_CONST char gGrowthAgeDebugFormat[7] DISC_INIT(gGrowthAgeDebugFormat, STRING);
DISC_CONST char gGrowthPath0DebugText[8] DISC_INIT(gGrowthPath0DebugText, STRING);
DISC_CONST char gGrowthPath3DebugText[8] DISC_INIT(gGrowthPath3DebugText, STRING);
DISC_CONST char gGrowthOddsDebugFormat[20] DISC_INIT(gGrowthOddsDebugFormat, STRING);
DISC_CONST char gGrowthDepartEndDebugText[19] DISC_INIT(gGrowthDepartEndDebugText, STRING);
DISC_CONST char gGrowthDepartStageDebugText[12] DISC_INIT(gGrowthDepartStageDebugText, STRING);
DISC_CONST char gGrowthAttackUpDebugText[9] DISC_INIT(gGrowthAttackUpDebugText, STRING);

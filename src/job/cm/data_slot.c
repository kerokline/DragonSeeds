/* The string of Team_RunSetupPanel (JOB/CM.X): JP 0x8009BB6C-0x8009BB74. The US
   disc does not have it, so only the JP config uses this file. The value comes
   from the disc (docs/native-data.md). */
#include "cm.h"

#define DISC_DATA "job/cm/data_slot.h"
#include "disc_data.h"

#ifdef VERSION_JP
DISC_CONST char gTeamSlotFormat[8] DISC_INIT(gTeamSlotFormat, STRING);
#endif

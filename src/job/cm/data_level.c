/* The strings of Gear_Level (JOB/CM.X): US 0x8009D7C0-0x8009D7D0,
   JP 0x8009BBE8-0x8009BBF8. The values come from the disc
   (docs/native-data.md). */
#include "cm.h"

#define DISC_DATA "job/cm/data_level.h"
#include "disc_data.h"

DISC_CONST char gGearWeaponLevelFormat[6] DISC_INIT(gGearWeaponLevelFormat, STRING);
/* The last 2 bytes are after the end of the string. They are not zero, and no
   C reads them. */
DISC_CONST char gGearReflectorLevelFormat[8] DISC_INIT(gGearReflectorLevelFormat, STRING);

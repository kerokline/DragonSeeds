/* The table of the pad vibration, JOB/VS.X:
   US 0x8009E674-0x8009E698, JP 0x8009CA7C-0x8009CAA0.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_vibration.h"
#include "disc_data.h"

DISC_CONST VibrationStep gVibrationPatterns[3] DISC_INIT(gVibrationPatterns, INPUT);

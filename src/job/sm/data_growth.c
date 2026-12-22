/* The strings of the name entry and of the growth, JOB/SM.X: .rodata US
   0x8009E050-0x8009E0C5, JP 0x8009C6C8-0x8009C731. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_growth.h"
#include "disc_data.h"

/* An empty name. NameEntry_Reset copies it. */
DISC_CONST NameString D_8009E050 DISC_INIT(D_8009E050, STRING);
DISC_CONST char D_8009E070[7] DISC_INIT(D_8009E070, STRING);
DISC_CONST char D_8009E078[8] DISC_INIT(D_8009E078, STRING);
DISC_CONST char D_8009E080[8] DISC_INIT(D_8009E080, STRING);
DISC_CONST char D_8009E088[20] DISC_INIT(D_8009E088, STRING);
DISC_CONST char D_8009E09C[19] DISC_INIT(D_8009E09C, STRING);
DISC_CONST char D_8009E0B0[12] DISC_INIT(D_8009E0B0, STRING);
DISC_CONST char D_8009E0BC[9] DISC_INIT(D_8009E0BC, STRING);

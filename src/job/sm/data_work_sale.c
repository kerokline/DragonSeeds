/* A work variable of the weapon shop, JOB/SM.X: .data US
   0x8010D2B4-0x8010D2B5, JP 0x800FB92C-0x800FB92D. The order is not the same
   on the two discs. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_work_sale.h"
#include "disc_data.h"

#ifdef VERSION_JP
u8 D_8010D2B4 DISC_INIT(D_8010D2B4, STATE);
#else
u8 D_8010D2B4 DISC_INIT(D_8010D2B4, STATE);
#endif

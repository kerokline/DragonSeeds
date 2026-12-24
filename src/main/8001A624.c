#include "common.h"
#include "exe.h"

s32 MemCardSync(s32 mode, s32 *cmd, s32 *result);

/* US 0x8001A624 */
s32 Card_Sync(void) {
    return MemCardSync(1, &D_80093700, &D_800937BC);
}

#include "common.h"
#include "exe.h"

void MemCardSync(s32 arg0, void *arg1, void *arg2);

/* US 0x8001A624 */
void Card_Sync(void) {
    MemCardSync(1, &D_80093700, &D_800937BC);
}

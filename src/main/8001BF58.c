#include "common.h"
#include "exe.h"

/* US 0x8001BF58 */
void Mode_Unused(void) {
    if (gMode.s.unk2 != 0) {
        gMode.s.unk2 = 0;
    }
}

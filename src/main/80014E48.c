#include "common.h"
#include "exe.h"

/* US 0x80014E48 */
void Pad_OpenPauseMenu(s32 arg0) {
    D_8008A738.confirm = 1;
    D_8008A738.cursor = 0;
    D_8008A738.state = 4;
    D_8008A738.padIndex = arg0;
}

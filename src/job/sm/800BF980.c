#include "common.h"

extern s32 gDlgTextState[9];

/* US 0x800BF980 */
void func_800BF980(void) {
    gDlgTextState[0] = 0;
    gDlgTextState[4] = 0;
    gDlgTextState[1] = 0;
    gDlgTextState[2] = 0;
    gDlgTextState[3] = 0;
    gDlgTextState[6] = 0;
    gDlgTextState[7] = 0;
    gDlgTextState[8] = 0;
}

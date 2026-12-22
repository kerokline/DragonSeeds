#include "sm.h"

/* US 0x800BF980 */
void Dlg_ResetText(void) {
    gDlgTextState.unk0 = 0;
    gDlgTextState.unk10 = 0;
    gDlgTextState.unk4 = 0;
    gDlgTextState.unk8 = 0;
    gDlgTextState.unkC = 0;
    gDlgTextDone = 0;
    gDlgTextHasMore = 0;
    gDlgTextState.unk20 = 0;
}

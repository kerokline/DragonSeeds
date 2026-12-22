#include "common.h"
extern s32 gDlgWork[];
/* US 0x800A6FA8 (JOB/DM.X) */
void Dlg_Reset(void) {
    gDlgWork[0] = 0;
    gDlgWork[4] = 0;
    gDlgWork[1] = 0;
    gDlgWork[2] = 0;
    gDlgWork[3] = 0;
    gDlgWork[6] = 0;
    gDlgWork[7] = 0;
    gDlgWork[8] = 0x40;
}

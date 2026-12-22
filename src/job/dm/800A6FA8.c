#include "dm.h"
/* US 0x800A6FA8 (JOB/DM.X) */
void Dlg_Reset(void) {
    gDlgWork.unk0 = 0;
    gDlgWork.unk10 = 0;
    gDlgWork.unk4 = 0;
    gDlgWork.unk8 = 0;
    gDlgWork.unkC = 0;
    gDlgWork.unk18 = 0;
    gDlgWork.unk1C = 0;
    gDlgWork.unk20 = 0x40;
}

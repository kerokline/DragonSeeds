#include "o1.h"

/* US 0x8009E2D4 (JOB/O1.X) */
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

#include "vm.h"

/* US 0x800A8658 (JOB/VM.X) */
void Card_ResetSavePanel(s32 arg0) {
#ifndef VERSION_JP
    gCardPanelFlags[arg0] = 0;
#endif
    gCardPanels[arg0].unk8 = 0;
    gCardPanels[arg0].unk0 = 0;
    gCardPanels[arg0].unk10 = 0;
    gCardPanels[arg0].unk18 = 0;
    gCardPanels[arg0].unk1C = 0;
}

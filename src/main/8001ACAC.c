#include "common.h"
#include "exe.h"

/* US 0x8001ACAC */
void Menu_ResetChoiceBox(s32 arg0) {
    D_80092148.idx = 0;
    D_80092148.state = arg0;
    D_80092148.unk8 = 0;
}

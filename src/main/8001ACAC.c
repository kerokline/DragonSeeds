#include "common.h"

extern s32 D_80092148[3];

/* US 0x8001ACAC */
void Menu_ResetChoiceBox(s32 arg0) {
    D_80092148[1] = 0;
    D_80092148[0] = arg0;
    D_80092148[2] = 0;
}

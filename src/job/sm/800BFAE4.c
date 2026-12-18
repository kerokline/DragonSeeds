#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 D_8010D144;
extern Unk24 D_80092170[];
extern s32 D_8008A774;
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800BFAE4 */
void func_800BFAE4(s32 arg0) {
    if (D_8010D144 != 0) {
        D_80092170[arg0].unkE = (D_8008A774 * 2 & 0x10) - 0x20;
        D_80092170[arg0].unkF = 0x90;
        D_80092170[arg0].unk4 = 8;
        D_80092170[arg0].unk6 = 0x58;
        func_80035610(&D_80092170[arg0], D_8005AC58[D_800972FC], 1);
    }
}

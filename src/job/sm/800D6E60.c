#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 D_8010DB20;
extern s32 D_8008A774;
extern s16 D_800972FC;
extern u8 D_8005AC80[][20];

/* US 0x800D6E60 */
void Dlg_DrawNextIcon(void) {
    Unk24 *p = &D_8010DB20;

    p->unkA = p->unk8 = 0x10;
    p->unkF = 0x90;
    p->unk4 = 8;
    p->unk6 = 0x58;
    p->unkE = (D_8008A774 * 2 & 0x10) - 0x20;
    func_80035610(p, D_8005AC80[D_800972FC], 1);
}

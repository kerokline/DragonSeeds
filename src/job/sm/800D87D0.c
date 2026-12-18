#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035440(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 D_8010DEF0;
extern Unk24 D_8010DDF0;
extern Unk24 D_8010DEA8;
extern Unk24 D_8010DE60;
extern Unk24 D_8010DF18;
extern Unk24 D_8010DC50[];
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800D87D0 */
void func_800D87D0(void) {
    func_80035440(&D_8010DEF0, D_8008A7D8[D_800972FC], 0);
    func_80035E30(&D_8010DDF0, D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DEA8, D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DE60, D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DF18, D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DC50[2], D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DC50[1], D_8008A7D8[D_800972FC], 1);
    func_80035E30(&D_8010DC50[0], D_8008A7D8[D_800972FC], 1);
}

#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

extern u16 D_8010D0B0[];
extern Unk24 D_8010DBC0[];
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DEA8;
extern Unk24 D_8010DDF0;
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern u8 D_8008A7B0[][20];

/* US 0x800DD1B8 */
void func_800DD1B8(void) {
    switch (D_8010D0B0[3]) {
    case 0:
        func_80035E30(&D_8010DBC0[0], D_8008A7B0[D_800972FC], 1);
        break;
    case 1:
        func_80035E30(&D_8010DBC0[1], D_8008A7B0[D_800972FC], 1);
        break;
    case 2:
        func_80035E30(&D_8010DBC0[2], D_8008A7B0[D_800972FC], 1);
        break;
    }
    func_80035E30(&D_8010DC50[0], D_8008A7D8[D_800972FC], 0);
    func_80035E30(&D_8010DC50[1], D_8008A7D8[D_800972FC], 0);
    func_80035E30(&D_8010DC50[2], D_8008A7D8[D_800972FC], 0);
    func_80035E30(&D_8010DEA8, D_8008A7D8[D_800972FC], 0);
    func_80035E30(&D_8010DDF0, D_8008A7D8[D_800972FC], 0);
}

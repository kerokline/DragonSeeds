#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(void *arg0, void *arg1, s32 arg2);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk8;

extern Unk24 D_8010DDA0;
extern Unk24 D_8010DDF0;
extern Unk24 D_8010DEA8[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DF18[];
extern Unk24 D_8010DCC0[];
extern Unk24 D_8010DD30[];
extern Unk24 D_8010DBC0[];
extern s32 gMuscleGameState;
extern Unk8 D_8010CC18[];
extern u16 D_8010CDF0[];
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800D8924 */
void func_800D8924(void) {
    func_80035E30(&D_8010DDA0, D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DDF0, D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DEA8[0], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DE60[0], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DF18[0], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DEA8[1], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DE60[1], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DF18[1], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DCC0[0], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DCC0[1], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DCC0[2], D_8008A7B0[D_800972FC], 1);
    func_80035E30(&D_8010DD30[1], D_8008A7B0[D_800972FC], 0);
    func_80035E30(&D_8010DBC0[1], D_8008A7B0[D_800972FC], 0);
    func_80035E30(&D_8010DBC0[0], D_8008A7B0[D_800972FC], 0);
    func_80035E30(&D_8010DBC0[2], D_8008A7B0[D_800972FC], 0);
    func_80035E30(&D_8010DBC0[3], D_8008A7B0[D_800972FC], 0);
    if (gMuscleGameState == 8) {
        D_8010DD30[0].unkE = D_8010CC18[D_8010CDF0[0]].unk0;
        D_8010DD30[0].unkF = D_8010CC18[D_8010CDF0[0]].unk2;
        D_8010DD30[0].unk8 = D_8010CC18[D_8010CDF0[0]].unk4;
        D_8010DD30[0].unkA = D_8010CC18[D_8010CDF0[0]].unk6;
        func_80035E30(&D_8010DD30[0], D_8008A7B0[D_800972FC], 0);
        func_80035E30(&D_8010DD30[2], D_8008A7B0[D_800972FC], 0);
    } else {
        func_80035E30(&D_8010DD30[0], D_8008A7B0[D_800972FC], 0);
    }
}

#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035440(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8;

extern s16 D_800972FC;
extern Unk24 D_8010DEF0;
extern Unk24 D_8010DDC8;
extern Unk24 D_8010DD30[];
extern Unk24 D_8010DDA0;
extern Unk24 D_8010DE60;
extern UnkAE40 D_8010AE40;
extern Unk8 D_8010CC18[];
extern u16 D_8010CDF0[];
extern u8 D_8008A7D8[][20];
extern u8 D_8008A7B0[][20];

/* US 0x800DCF14 */
void func_800DCF14(void) {
    func_80035440(&D_8010DEF0, D_8008A7D8[D_800972FC], 0);
    D_8010DDC8.unkE = D_8010CC18[2].unk0;
    D_8010DDC8.unkF = D_8010CC18[2].unk2;
    D_8010DDC8.unk8 = D_8010CC18[2].unk4;
    D_8010DDC8.unkA = D_8010CC18[2].unk6;
    func_80035E30(&D_8010DDC8, D_8008A7B0[D_800972FC], 0);
    func_80035E30(&D_8010DD30[1], D_8008A7B0[D_800972FC], 0);
    if ((u16)D_8010AE40.unk14 < 10) {
        D_8010DD30[0].unkE = D_8010CC18[D_8010CDF0[(u16)D_8010AE40.unk14]].unk0;
        D_8010DD30[0].unkF = D_8010CC18[D_8010CDF0[(u16)D_8010AE40.unk14]].unk2;
        D_8010DD30[0].unk8 = D_8010CC18[D_8010CDF0[(u16)D_8010AE40.unk14]].unk4;
        D_8010DD30[0].unkA = D_8010CC18[D_8010CDF0[(u16)D_8010AE40.unk14]].unk6;
        func_80035E30(&D_8010DD30[0], D_8008A7B0[D_800972FC], 0);
    } else if ((u16)D_8010AE40.unk14 == 10) {
        D_8010DD30[0].unkE = D_8010CC18[D_8010CDF0[0]].unk0;
        D_8010DD30[0].unkF = D_8010CC18[D_8010CDF0[0]].unk2;
        D_8010DD30[0].unk8 = D_8010CC18[D_8010CDF0[0]].unk4;
        D_8010DD30[0].unkA = D_8010CC18[D_8010CDF0[0]].unk6;
        func_80035E30(&D_8010DD30[0], D_8008A7B0[D_800972FC], 0);
        func_80035E30(&D_8010DDA0, D_8008A7B0[D_800972FC], 0);
    } else if ((u16)D_8010AE40.unk14 == 20) {
        D_8010DD30[0].unkE = D_8010CC18[D_8010CDF0[0]].unk0;
        D_8010DD30[0].unkF = D_8010CC18[D_8010CDF0[0]].unk2;
        D_8010DD30[0].unk8 = D_8010CC18[D_8010CDF0[0]].unk4;
        D_8010DD30[0].unkA = D_8010CC18[D_8010CDF0[0]].unk6;
        func_80035E30(&D_8010DD30[0], D_8008A7B0[D_800972FC], 0);
        func_80035E30(&D_8010DE60, D_8008A7B0[D_800972FC], 0);
    }
}

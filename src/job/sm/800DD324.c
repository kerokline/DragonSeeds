#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkD05C;

extern s16 D_8010D0B0[3];
extern UnkD05C D_8010D05C[];
extern Unk24 D_8010DBC0[];

/* US 0x800DD324 */
void func_800DD324(void) {
    s16 a = func_800149F4(11);
    s16 b = func_800149F4(11);
    s16 c = func_800149F4(11);

    if (a == b) {
        a = 11;
    } else if (b == c) {
        b = 11;
    } else if (a == c) {
        c = 11;
    }
    D_8010D0B0[0] = a;
    D_8010D0B0[1] = b;
    D_8010D0B0[2] = c;
    D_8010DBC0[0].unk4 = D_8010D05C[a].unk0;
    D_8010DBC0[0].unk6 = D_8010D05C[a].unk2;
    D_8010DBC0[1].unk4 = D_8010D05C[b].unk0;
    D_8010DBC0[1].unk6 = D_8010D05C[b].unk2;
    D_8010DBC0[2].unk4 = D_8010D05C[c].unk0;
    D_8010DBC0[2].unk6 = D_8010D05C[c].unk2;
}

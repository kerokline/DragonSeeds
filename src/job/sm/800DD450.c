#include "sm.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkD05C;

extern u16 D_8010D0B0[3];
extern UnkD05C D_8010D05C[];
extern Unk24 D_8010DBC0[];

/* US 0x800DD450 */
void func_800DD450(void) {
    if (D_8010D0B0[0] == D_8010D0B0[1] || D_8010D0B0[1] == D_8010D0B0[2] ||
        D_8010D0B0[0] == D_8010D0B0[2] ||
        (D_8010D0B0[0] == D_8010D0B0[1]) == D_8010D0B0[2]) {
        D_8010D0B0[0] = 9;
        D_8010D0B0[1] = 10;
        D_8010D0B0[2] = 11;
    }
    D_8010DBC0[0].unk4 = D_8010D05C[D_8010D0B0[0]].unk0;
    D_8010DBC0[0].unk6 = D_8010D05C[D_8010D0B0[0]].unk2;
    D_8010DBC0[1].unk4 = D_8010D05C[D_8010D0B0[1]].unk0;
    D_8010DBC0[1].unk6 = D_8010D05C[D_8010D0B0[1]].unk2;
    D_8010DBC0[2].unk4 = D_8010D05C[D_8010D0B0[2]].unk0;
    D_8010DBC0[2].unk6 = D_8010D05C[D_8010D0B0[2]].unk2;
}

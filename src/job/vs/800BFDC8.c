#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

void func_8001A6DC(s32 arg0);

extern s32 D_800EF890[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s16 D_800C9108[];

/* US 0x800BFDC8 */
void func_800BFDC8(void) {
    s32 i;

    if (D_800EF890[0] != -1 && D_800EF890[1] != -1 &&
        D_800EF890[0] - 0x1C == D_800EF890[1] - 0x30) {
        if (D_800EF890[0] < 0x2D ||
            (D_800EE5B8[0].unk38 == D_800EE5B8[1].unk38 &&
             D_800C9108[D_800EE5B8[0].unk3C] == D_800C9108[D_800EE5B8[1].unk3C])) {
            D_800EF890[1] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800EF890[i] != -1) {
            func_8001A6DC(D_800EF890[i]);
        }
    }
}

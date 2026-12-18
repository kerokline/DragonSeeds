#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

extern s32 D_800EDB78;
extern s32 D_800EDB68[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s32 D_800EDB58;
extern s32 D_800EDC00;

/* US 0x800C4478 */
void func_800C4478(void) {
    if (D_800EDB68[D_800EDB78] != 4) {
        D_800EEDF8[0].unk14 += 5;
    }
    if (D_800EDB68[D_800EDB78] != 4) {
        D_800EEDF8[1].unk14 += 5;
    }
    D_800EDB58 = 0;
    D_800EDC00 &= ~0x600;
}

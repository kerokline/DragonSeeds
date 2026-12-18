#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

extern s32 D_800EE5B0;
extern s32 D_800EDB38[];
extern s32 D_800C7968[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s32 D_800EDC00;

/* US 0x800BC1CC */
void func_800BC1CC(void) {
#ifdef VERSION_JP
    if (*(D_800EDB38 + D_800EE5B0) == -1 || (D_800EDC00 & D_800C7968[D_800EE5B0])) {
#else
    if (D_800EDB38[D_800EE5B0] == -1 || (D_800EDC00 & D_800C7968[D_800EE5B0])) {
#endif
        D_800EEDF8[D_800EE5B0].unk14 += 10;
    }
}

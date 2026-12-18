#include "common.h"

extern s32 D_800EDB58;
extern s32 D_800EDC00;
extern s32 D_800C8E04[];
extern void (*D_800C8E28[])(void);
extern void (*D_800EE0FC)(void);

/* US 0x800C4508 */
void func_800C4508(void) {
    if (D_800EDB58 & 0x40000000) {
        D_800EDB58 = D_800C8E04[(D_800EDC00 >> 9) & 3];
    }
    D_800EE0FC = D_800C8E28[*(u8 *)&D_800EDB58];
    D_800EE0FC();
}

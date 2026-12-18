#include "common.h"

extern s32 D_800EDBFC;
extern s16 D_800EDB7C[];
extern u16 D_800EC0FC[];
extern void (*D_800C91A0[])(void);
extern void (*D_800EE0C8)(void);

/* US 0x800C3218 */
void func_800C3218(void) {
    for (D_800EDBFC = 0; D_800EDBFC < 2; D_800EDBFC++) {
        if (D_800EDB7C[D_800EDBFC] != -1) {
            D_800EC0FC[D_800EDBFC]++;
            D_800EE0C8 = D_800C91A0[*(u8 *)&D_800EDB7C[D_800EDBFC]];
            D_800EE0C8();
        }
    }
}

#include "common.h"

extern s32 D_800EDB78;
extern s32 D_800EF888;
extern s32 D_800EE5B0;
extern s32 D_800EDB68[][2];
extern s32 D_8008D610[];
extern s32 D_800C8D44[];
extern s32 D_800C8D4C[];

/* US 0x800BB850 */
void func_800BB850(void) {
    if (D_800EDB68[D_800EF888][D_800EDB78] != 1) {
        if (D_8008D610[2] == 2) {
            D_800EDB68[D_800EE5B0][D_800EDB78] = 6;
        } else {
            D_8008D610[2]++;
            D_8008D610[D_800C8D44[D_800EE5B0]] = D_800C8D4C[D_800EE5B0 ^ 1];
        }
    } else {
        D_8008D610[D_800C8D44[D_800EE5B0]] = D_800C8D4C[D_800EE5B0 ^ 1];
    }
}

#include "common.h"

extern s32 D_800F0518;
extern s32 D_800EF0E8;
extern s32 D_800EDB68[][2];
extern s32 D_800EDB78;
extern s32 D_8008D610[];
extern s32 D_800EDB40;

/* US 0x800C1184 */
void func_800C1184(s32 arg0) {
    s32 i;

    if ((D_800F0518 & 0xFFFF) == 6) {
        return;
    }
    switch (arg0) {
    case 0:
        D_800EF0E8 = 0;
        if (D_800EDB68[0][D_800EDB78] == 4 && D_800EDB68[1][D_800EDB78] == 4) {
            D_800EF0E8 = 1;
        } else {
            for (i = 0; i < 2; i++) {
                if (D_800EDB68[i][D_800EDB78] == 4) {
                    if (D_8008D610[2] == 0 && D_800EDB68[i ^ 1][D_800EDB78] == 1) {
                        D_800EF0E8 = i + 1;
                    }
                    if (D_8008D610[2] == 1 && D_800EDB68[i ^ 1][D_800EDB78] == 2) {
                        D_800EF0E8 = i + 13;
                    }
                }
            }
        }
        if (D_800EF0E8 == 0) {
            D_800EDB40 = 1;
        }
        break;
    case 1:
        if (D_800EDB68[0][D_800EDB78] == 4 && D_800EDB68[1][D_800EDB78] == 4) {
            D_800EF0E8 = 2;
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            if (D_800EDB68[i ^ 1][D_800EDB78] == 4 && D_800EDB68[i][D_800EDB78] == 5) {
                D_800EF0E8 = i + 3;
            }
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            if (D_8008D610[2] == 1 && D_800EDB68[i][D_800EDB78] == 1) {
                D_800EF0E8 = i + 3;
            }
        }
        break;
    case 4:
        for (i = 0; i < 2; i++) {
            if (D_8008D610[2] == 2 && D_800EDB68[i][D_800EDB78] == 2) {
                D_800EF0E8 = i + 3;
            }
        }
        break;
    case 5:
        D_800EF0E8 = 0;
        D_800EDB40 = 1;
        break;
    }
}

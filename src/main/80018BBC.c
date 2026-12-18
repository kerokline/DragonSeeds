#include "common.h"

void func_8001FA5C(s16 arg0);
void func_8002AD80(s16 arg0);
extern u8 D_8009216C[];
extern u8 D_80092168[];
extern s16 D_800922E8[];
extern s16 D_800922D8[];
extern s32 D_80092118[][2];

/* US 0x80018BBC */
void func_80018BBC(s32 mask) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            if (D_8009216C[i + 1] != 0) {
                D_8009216C[i + 1] = 0;
                func_8001FA5C(D_800922E8[i + 1]);
            }
            if (D_80092168[i + 1] != 0) {
                D_80092168[i + 1] = 0;
                func_8002AD80(D_800922D8[i + 1]);
            }
            D_80092118[i + 1][0] = -1;
            D_80092118[i + 1][1] = -1;
        }
    }
}

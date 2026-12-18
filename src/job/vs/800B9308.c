#include "common.h"

void func_800B82C0(s32 arg0);

extern s16 D_800ED6A0[][2];
extern s16 D_800EB878[][2];
extern s16 D_800EC0C8[][2];
extern s16 D_800EC6F8[][2];

/* US 0x800B9308 */
void func_800B9308(s32 arg0, s32 arg1) {
    s16 i;
    s16 j;

    for (j = 0; j < 30; j++) {
        D_800ED6A0[j][0] = 0;
        D_800ED6A0[j][1] = 0;
        D_800EB878[j][0] = 1;
        D_800EB878[j][1] = 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_800EC0C8[j][i] = 0;
            D_800EC6F8[j][i] = 1;
        }
    }
    func_800B82C0(arg1);
}

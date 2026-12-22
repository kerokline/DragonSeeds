#include "common.h"

extern s16 D_800ED520[][24];
extern s16 D_800EC798[][24];
extern s16 D_800ED5D8[][24];
extern s16 D_800EC938[][24];
extern s16 D_800EC068[][24];
extern s16 D_800EC9A0[][24];
extern s16 D_800ED350[][24];
extern s16 D_800EC738[][24];
extern s16 D_800ED4C0[][24];
extern s16 D_800EBE08[][40];
extern s16 D_800EC898[][40];
extern s16 D_800EC328[][20];
extern s16 D_800ECF38[][16];
extern s16 D_800EC1F8[];
extern s16 D_800ED67C[];
extern s16 D_800EDAD4[];
extern s16 D_800ECB48[];
extern s16 gFxChargeTimer[];
extern s16 D_800ED00C[];
extern s16 D_800ED580[];
extern s16 D_800EBEA8[];
extern s16 D_800EB870[];
extern s16 D_8008D688[];
extern s16 D_800ECA10[];

/* US 0x8009FAC0 */
void Fx_ResetState(void) {
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            D_800ED520[i][j] = j;
            D_800EC798[i][j] = j * 128;
            D_800ED5D8[i][j] = j * 1024;
            D_800EC938[i][j] = j;
            D_800EC068[i][j] = j * 128;
            D_800EC9A0[i][j] = j * 1024;
            D_800ED350[i][j] = j;
            D_800EC738[i][j] = j * 128;
            D_800ED4C0[i][j] = j * 1024;
            D_800EBE08[i][j] = j * 1024;
            D_800EC898[i][j] = j * 128;
            D_800EC328[i][j] = 0;
            D_800ECF38[i][j] = 0;
        }
        D_800EC1F8[i] = 0;
        D_800ED67C[i] = 0;
        D_800EDAD4[i] = 0;
        D_800ECB48[i] = 0;
        gFxChargeTimer[i] = 0;
        D_800ED00C[i] = 0;
        D_800ED580[i] = 0;
        D_800EBEA8[i] = 0;
        D_800EB870[i] = 0;
        D_8008D688[i] = 0;
        D_800ECA10[i] = 0;
    }
}

#include "common.h"

typedef struct {
    u8 unk0[4];
    s16 unk4;
    s16 unk6;
    u8 unk8[6];
    u8 unkE;
    u8 unkF;
    u8 unk10[0x14];
} D_80092170_t;

typedef struct {
    u8 unk0[0x14];
} D_8005AC58_t;

extern s32 D_8009E724;
extern D_80092170_t D_80092170[];
extern s32 D_8008A774;
extern s16 D_800972FC;
extern D_8005AC58_t D_8005AC58[];

void func_80035610(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);

/* US 0x8009E304 (JOB/O1.X) */
void func_8009E304(s32 arg0) {
    if (D_8009E724 != 0) {
        D_80092170[arg0].unkE = ((D_8008A774 * 2) & 0x10) - 0x20;
        D_80092170[arg0].unkF = 0x90;
        D_80092170[arg0].unk4 = 8;
        D_80092170[arg0].unk6 = 0x58;
        func_80035610(&D_80092170[arg0], &D_8005AC58[D_800972FC], 1);
    }
}

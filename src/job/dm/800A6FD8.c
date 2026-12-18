#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s16 unkC;
    s8 unkE;
    u8 unkF;
    s32 unk10[5];
} S36;

typedef struct {
    s32 unk0[5];
} S20;

extern s32 D_800C2674;
extern S36 D_80092170[];
extern s32 D_8008A774;
extern s16 D_800972FC;
extern S20 D_8005AC58[];
void func_80035610(S36 *, S20 *, s32);

/* US 0x800A6FD8 (JOB/DM.X) */
void func_800A6FD8(s32 arg0) {
    if (D_800C2674 != 0) {
        D_80092170[arg0].unkE = ((D_8008A774 * 2) & 0x10) - 0x20;
        D_80092170[arg0].unkF = 0x90;
        D_80092170[arg0].unk4 = 8;
        D_80092170[arg0].unk6 = 0x58;
        func_80035610(&D_80092170[arg0], &D_8005AC58[D_800972FC], 1);
    }
}

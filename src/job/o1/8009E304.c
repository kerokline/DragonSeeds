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

extern s32 gDlgPageWait;
extern D_80092170_t gSprites[];
extern s32 gFrameCount;
extern s16 D_800972FC;
extern D_8005AC58_t gOt0[];

void func_80035610(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);

/* US 0x8009E304 (JOB/O1.X) */
void Dlg_DrawPageIcon(s32 arg0) {
    if (gDlgPageWait != 0) {
        gSprites[arg0].unkE = ((gFrameCount * 2) & 0x10) - 0x20;
        gSprites[arg0].unkF = 0x90;
        gSprites[arg0].unk4 = 8;
        gSprites[arg0].unk6 = 0x58;
        func_80035610(&gSprites[arg0], &gOt0[D_800972FC], 1);
    }
}

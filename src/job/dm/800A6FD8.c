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

extern s32 gDlgPageDone;
extern S36 gSprites[];
extern s32 gFrameCount;
extern s16 D_800972FC;
extern S20 gOt0[];
void func_80035610(S36 *, S20 *, s32);

/* US 0x800A6FD8 (JOB/DM.X) */
void Dlg_DrawPageIcon(s32 arg0) {
    if (gDlgPageDone != 0) {
        gSprites[arg0].unkE = ((gFrameCount * 2) & 0x10) - 0x20;
        gSprites[arg0].unkF = 0x90;
        gSprites[arg0].unk4 = 8;
        gSprites[arg0].unk6 = 0x58;
        func_80035610(&gSprites[arg0], &gOt0[D_800972FC], 1);
    }
}

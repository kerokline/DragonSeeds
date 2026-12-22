#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} D_8009E708_t;

extern D_8009E708_t gDlgWork;

/* US 0x8009E2D4 (JOB/O1.X) */
void Dlg_Reset(void) {
    gDlgWork.unk0 = 0;
    gDlgWork.unk10 = 0;
    gDlgWork.unk4 = 0;
    gDlgWork.unk8 = 0;
    gDlgWork.unkC = 0;
    gDlgWork.unk18 = 0;
    gDlgWork.unk1C = 0;
    gDlgWork.unk20 = 0x40;
}

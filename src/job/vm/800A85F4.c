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
    s32 unk24;
} S40;

extern s32 gCardPanelFlags[];
extern S40 gCardPanels[];

/* US 0x800A85F4 (JOB/VM.X) */
void Card_ResetLoadPanel(s32 arg0) {
#ifndef VERSION_JP
    gCardPanelFlags[arg0] = 0;
#endif
    gCardPanels[arg0].unk8 = 0;
    gCardPanels[arg0].unk0 = 0;
    gCardPanels[arg0].unk10 = 0;
    gCardPanels[arg0].unk18 = 0;
    gCardPanels[arg0].unk1C = 0;
}

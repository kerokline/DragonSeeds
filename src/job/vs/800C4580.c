#include "vs.h"

s32 ratan2(s32 arg0, s32 arg1);

/* US 0x800C4580 */
void Cam_StoreView(void) {
    s32 r;
    s32 x = gCamView.vpx;

    r = ratan2(gCamView.vpz - gCamView.vrz, x - gCamView.vrx);
    gBattleState[5] = r & 0xFFF;
    gCamView.super = 0;
    gCamLine.unk0 = gCamView.vpx;
    gCamLine.unk4 = gCamView.vpy;
    gCamLine.unk8 = gCamView.vpz;
    gCamLine.unkC = gCamView.vrx;
    gCamLine.unk10 = gCamView.vry;
    gCamLine.unk14 = gCamView.vrz;
}

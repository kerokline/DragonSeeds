#include "common.h"
#include "exe.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct_800FBA10;

s32 ratan2(s32 arg0, s32 arg1);

extern Struct_800FBA10 D_800FBA10;

/* US 0x800C4580 */
void Cam_StoreView(void) {
    s32 r;
    s32 x = gCamView.vpx;

    r = ratan2(gCamView.vpz - gCamView.vrz, x - gCamView.vrx);
    D_8008D610[5] = r & 0xFFF;
    gCamView.super = 0;
    D_800FBA10.unk0 = gCamView.vpx;
    D_800FBA10.unk4 = gCamView.vpy;
    D_800FBA10.unk8 = gCamView.vpz;
    D_800FBA10.unkC = gCamView.vrx;
    D_800FBA10.unk10 = gCamView.vry;
    D_800FBA10.unk14 = gCamView.vrz;
}

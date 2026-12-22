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
} Struct_8008A790;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct_800FBA10;

s32 func_80035060(s32 arg0, s32 arg1);

extern Struct_8008A790 gCamView;
extern s32 D_8008D624;
extern Struct_800FBA10 D_800FBA10;

/* US 0x800C4580 */
void Cam_StoreView(void) {
    s32 r;
    s32 x = gCamView.unk0;

    r = func_80035060(gCamView.unk8 - gCamView.unk14, x - gCamView.unkC);
    D_8008D624 = r & 0xFFF;
    gCamView.unk1C = 0;
    D_800FBA10.unk0 = gCamView.unk0;
    D_800FBA10.unk4 = gCamView.unk4;
    D_800FBA10.unk8 = gCamView.unk8;
    D_800FBA10.unkC = gCamView.unkC;
    D_800FBA10.unk10 = gCamView.unk10;
    D_800FBA10.unk14 = gCamView.unk14;
}

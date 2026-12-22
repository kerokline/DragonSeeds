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
} Struct_800EDB80;

void GsSetProjection(s32 arg0);
void GsSetRefView2(Struct_8008A790 *arg0);

extern Struct_8008A790 gCamView;
extern s32 gCamOrbitMotion;
extern Struct_800EDB80 D_800EDB80;

/* US 0x800C4610 */
void Cam_Init(void) {
    GsSetProjection(500);
    gCamView.unk0 = 0;
    gCamView.unk4 = -2000;
    gCamView.unk8 = 0;
    gCamView.unkC = 0;
    gCamView.unk10 = -430;
    gCamView.unk14 = 0;
    gCamView.unk18 = 0;
    gCamView.unk1C = 0;
    GsSetRefView2(&gCamView);
    gCamOrbitMotion = 0;
    D_800EDB80.unk0 = 0;
    D_800EDB80.unk4 = 0x80;
}

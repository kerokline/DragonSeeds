#include "common.h"
#include "exe.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDB80;

void GsSetProjection(s32 arg0);
void GsSetRefView2(GsRVIEW2 *arg0);

extern s32 gCamOrbitMotion;
extern Struct_800EDB80 D_800EDB80;

/* US 0x800C4610 */
void Cam_Init(void) {
    GsSetProjection(500);
    gCamView.vpx = 0;
    gCamView.vpy = -2000;
    gCamView.vpz = 0;
    gCamView.vrx = 0;
    gCamView.vry = -430;
    gCamView.vrz = 0;
    gCamView.rz = 0;
    gCamView.super = 0;
    GsSetRefView2(&gCamView);
    gCamOrbitMotion = 0;
    D_800EDB80.unk0 = 0;
    D_800EDB80.unk4 = 0x80;
}

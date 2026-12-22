#include "common.h"
#include "exe.h"

void GsSetProjection(s32 h);
void GsSetRefView2(GsRVIEW2 *v);
void GsSetFlatLight(s32 id, GsF_LIGHT *lt);
void GsSetAmbient(s32 r, s32 g, s32 b);
void GsSetLightMode(s32 mode);
void GsSetFogParam(GsFOGPARAM *fog);

/* US 0x800139F8 */
void Gfx_InitView(void) {
    D_8008A788 = 1000;
    GsSetProjection(1000);
    gCamView.vpx = 0;
    gCamView.vpy = 0;
    gCamView.vpz = -0x400;
    gCamView.vrx = 0;
    gCamView.vry = 0;
    gCamView.vrz = 0;
    gCamView.rz = 0;
    gCamView.super = 0;
    GsSetRefView2(&gCamView);
    D_8008A9D8[0].vx = 0;
    D_8008A9D8[0].vy = 100;
    D_8008A9D8[0].vz = 0;
    D_8008A9D8[0].r = 0x80;
    D_8008A9D8[0].g = 0x80;
    D_8008A9D8[0].b = 0x80;
    GsSetFlatLight(0, &D_8008A9D8[0]);
    D_8008A9D8[1].vx = 0;
    D_8008A9D8[1].vy = 0;
    D_8008A9D8[1].vz = 100;
    D_8008A9D8[1].r = 0x80;
    D_8008A9D8[1].g = 0x80;
    D_8008A9D8[1].b = 0x80;
    GsSetFlatLight(1, &D_8008A9D8[1]);
    D_8008A9D8[2].vx = 1;
    D_8008A9D8[2].vy = 1;
    D_8008A9D8[2].vz = 1;
    D_8008A9D8[2].r = 0;
    D_8008A9D8[2].g = 0;
    D_8008A9D8[2].b = 0;
    GsSetFlatLight(2, &D_8008A9D8[2]);
    GsSetAmbient(0x80, 0x80, 0x80);
    GsSetLightMode(0);
    D_800884C8.dqa = -D_8008A788 * 64 * 100 / D_8008A788;
    D_800884C8.dqb = 0x01400000;
    D_800884C8.bfc = 0;
    D_800884C8.gfc = 0;
    D_800884C8.rfc = 0;
    GsSetFogParam(&D_800884C8);
}

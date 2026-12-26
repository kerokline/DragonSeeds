#include "vs.h"

void GsSetFlatLight(s32 arg0, GsF_LIGHT *arg1);
void GsSetAmbient(s32 arg0, s32 arg1, s32 arg2);
void GsSetLightMode(s32 arg0);
void SetFogNearFar(s32 arg0, s32 arg1, s32 arg2);
void SetFarColor(s32 arg0, s32 arg1, s32 arg2);

/* US 0x800BF1F4 */
void Battle_InitLights(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_8008A9D8[i].vx = gBattleLights[i].vx;
        D_8008A9D8[i].vy = gBattleLights[i].vy;
        D_8008A9D8[i].vz = gBattleLights[i].vz;
        D_8008A9D8[i].r = gBattleLights[i].r;
        D_8008A9D8[i].g = gBattleLights[i].g;
        D_8008A9D8[i].b = gBattleLights[i].b;
        GsSetFlatLight(i, &D_8008A9D8[i]);
    }
    GsSetAmbient(0x200, 0x200, 0x200);
    GsSetLightMode(1);
    SetFogNearFar(6000, 9000, 500);
    SetFarColor(gArenaFogColors[gArenaId], gArenaFogColors[gArenaId], gArenaFogColors[gArenaId]);
}

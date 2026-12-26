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
        gLights[i].vx = gBattleLights[i].vx;
        gLights[i].vy = gBattleLights[i].vy;
        gLights[i].vz = gBattleLights[i].vz;
        gLights[i].r = gBattleLights[i].r;
        gLights[i].g = gBattleLights[i].g;
        gLights[i].b = gBattleLights[i].b;
        GsSetFlatLight(i, &gLights[i]);
    }
    GsSetAmbient(0x200, 0x200, 0x200);
    GsSetLightMode(1);
    SetFogNearFar(6000, 9000, 500);
    SetFarColor(gArenaFogColors[gArenaId], gArenaFogColors[gArenaId], gArenaFogColors[gArenaId]);
}

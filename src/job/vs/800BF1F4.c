#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    u8 r;
    u8 g;
    u8 b;
} Struct_8008A9D8;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 r;
    s32 g;
    s32 b;
} Struct_800C90A8;

void GsSetFlatLight(s32 arg0, Struct_8008A9D8 *arg1);
void GsSetAmbient(s32 arg0, s32 arg1, s32 arg2);
void GsSetLightMode(s32 arg0);
void SetFogNearFar(s32 arg0, s32 arg1, s32 arg2);
void SetFarColor(s32 arg0, s32 arg1, s32 arg2);

extern Struct_8008A9D8 D_8008A9D8[];
extern Struct_800C90A8 D_800C90A8[];
extern s32 gArenaId;
extern s32 D_800C90F0[];

/* US 0x800BF1F4 */
void Battle_InitLights(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_8008A9D8[i].vx = D_800C90A8[i].vx;
        D_8008A9D8[i].vy = D_800C90A8[i].vy;
        D_8008A9D8[i].vz = D_800C90A8[i].vz;
        D_8008A9D8[i].r = D_800C90A8[i].r;
        D_8008A9D8[i].g = D_800C90A8[i].g;
        D_8008A9D8[i].b = D_800C90A8[i].b;
        GsSetFlatLight(i, &D_8008A9D8[i]);
    }
    GsSetAmbient(0x200, 0x200, 0x200);
    GsSetLightMode(1);
    SetFogNearFar(6000, 9000, 500);
    SetFarColor(D_800C90F0[gArenaId], D_800C90F0[gArenaId], D_800C90F0[gArenaId]);
}

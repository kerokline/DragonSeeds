#include "vs.h"

void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base);

/* US 0x800BF71C */
void Battle_InitCoords(void) {
    s32 i;

    GsInitCoordinate2(0, &gModelCoords[2]);
    GsInitCoordinate2(0, &gModelCoords[3]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[0]);
    GsInitCoordinate2(&gModelCoords[0], &gModelCoords[4]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[1]);
    GsInitCoordinate2(&gModelCoords[1], &gModelCoords[5]);
    for (i = 0; i < 100; i++) {
        GsInitCoordinate2(&gModelCoords[0], &gModelPartCoords[0][i]);
        GsInitCoordinate2(&gModelCoords[1], &gModelPartCoords[1][i]);
    }
    GsInitCoordinate2(&gModelCoords[3], &gArenaFloorCoord);
    for (i = 0; i < 20; i++) {
        GsInitCoordinate2(&gModelCoords[0], &gFighterEffectCoords[0][i]);
        GsInitCoordinate2(&gModelCoords[1], &gFighterEffectCoords[1][i]);
    }
    gModelStartRot.vz = 0;
    gModelStartRot.vy = 0;
    gModelStartRot.vx = 0;
    gModelRots[0] = gModelStartRot;
    gModelRots[1] = gModelStartRot;
    gModelRots[2] = gModelStartRot;
    gModelRots[3] = gModelStartRot;
    gArenaFloorRot = gModelStartRot;
    for (i = 0; i < 100; i++) {
        D_80091778[0][i] = gModelStartRot;
        D_80091778[1][i] = gModelStartRot;
    }
    for (i = 0; i < 20; i++) {
        D_800F0578[0][i] = gModelStartRot;
        D_800F0578[1][i] = gModelStartRot;
    }
}

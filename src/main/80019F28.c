#include "common.h"
#include "exe.h"

void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base);

/* US 0x80019F28 */
void Model_InitCoords(void) {
    s32 i;

    GsInitCoordinate2(0, &gModelCoords[2]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[0]);
    GsInitCoordinate2(&gModelCoords[0], &gModelCoords[4]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[1]);
    GsInitCoordinate2(&gModelCoords[1], &gModelCoords[5]);
    for (i = 0; i < 100; i++) {
        GsInitCoordinate2(&gModelCoords[0], &gModelPartCoords[0][i]);
        GsInitCoordinate2(&gModelCoords[1], &gModelPartCoords[1][i]);
    }
    D_80092058.vz = 0;
    D_80092058.vy = 0;
    D_80092058.vx = 0;
    gModelRots[0] = D_80092058;
    gModelRots[1] = D_80092058;
    gModelRots[2] = D_80092058;
    gModelRots[3] = D_80092058;
}

#include "common.h"

typedef struct {
    u8 unk0[0x50];
} GsCOORDINATE2;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base);
extern GsCOORDINATE2 gModelCoords[];
extern GsCOORDINATE2 D_8008D8F8[];
extern SVECTOR gModelRots[];
extern SVECTOR D_80092058;

/* US 0x80019F28 */
void Model_InitCoords(void) {
    s32 i;

    GsInitCoordinate2(0, &gModelCoords[2]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[0]);
    GsInitCoordinate2(&gModelCoords[0], &gModelCoords[4]);
    GsInitCoordinate2(&gModelCoords[2], &gModelCoords[1]);
    GsInitCoordinate2(&gModelCoords[1], &gModelCoords[5]);
    for (i = 0; i < 100; i++) {
        GsInitCoordinate2(&gModelCoords[0], &D_8008D8F8[i]);
        GsInitCoordinate2(&gModelCoords[1], &D_8008D8F8[i + 100]);
    }
    D_80092058.vz = 0;
    D_80092058.vy = 0;
    D_80092058.vx = 0;
    gModelRots[0] = D_80092058;
    gModelRots[1] = D_80092058;
    gModelRots[2] = D_80092058;
    gModelRots[3] = D_80092058;
}

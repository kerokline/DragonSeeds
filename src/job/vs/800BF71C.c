#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), kept opaque here. */
typedef struct {
    u8 data[0x50];
} GsCOORDINATE2;

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *base);

extern GsCOORDINATE2 gModelCoords[];
extern GsCOORDINATE2 D_8008D8F8[];
extern GsCOORDINATE2 D_800F0520;
extern GsCOORDINATE2 D_800EF898[];
extern SVECTOR D_80092058;
extern SVECTOR gModelRots[];
extern SVECTOR D_800FBA00;
extern SVECTOR D_80091778[2][100];
extern SVECTOR D_800F0578[2][20];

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
        GsInitCoordinate2(&gModelCoords[0], &D_8008D8F8[i]);
        GsInitCoordinate2(&gModelCoords[1], &D_8008D8F8[i + 100]);
    }
    GsInitCoordinate2(&gModelCoords[3], &D_800F0520);
    for (i = 0; i < 20; i++) {
        GsInitCoordinate2(&gModelCoords[0], &D_800EF898[i]);
        GsInitCoordinate2(&gModelCoords[1], &D_800EF898[i + 20]);
    }
    D_80092058.vz = 0;
    D_80092058.vy = 0;
    D_80092058.vx = 0;
    gModelRots[0] = D_80092058;
    gModelRots[1] = D_80092058;
    gModelRots[2] = D_80092058;
    gModelRots[3] = D_80092058;
    D_800FBA00 = D_80092058;
    for (i = 0; i < 100; i++) {
        D_80091778[0][i] = D_80092058;
        D_80091778[1][i] = D_80092058;
    }
    for (i = 0; i < 20; i++) {
        D_800F0578[0][i] = D_80092058;
        D_800F0578[1][i] = D_80092058;
    }
}

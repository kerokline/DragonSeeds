#include "common.h"
#include "exe.h"

void GsInitCoordinate2(s32 super, GsCOORDINATE2 *c);

#ifdef VERSION_JP
/* JP keeps the second mode byte apart from the first. */
#define MODE_Y D_80060200_jp
#else
#define MODE_Y D_8009D650[1]
#endif

/* US 0x80051090 */
void Shot_SetPath(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, u16 frames) {
    D_8009D710[0] = x0;
    D_8009D710[1] = -y0;
    D_8009D710[2] = z0;
    D_8009D708[0] = x1;
    D_8009D708[1] = -y1;
    D_8009D708[2] = z1;
    D_8009D6D8 = frames;
    GsInitCoordinate2(0, &D_8009D680);
    D_8009D6D0.vx = D_8009D6D0.vy = D_8009D6D0.vz = 0;
    D_8009D680.coord.t[2] = D_8009D710[2];
    if (D_8009D708[0] < D_8009D710[0]) {
        D_8009D678[0] = (D_8009D710[0] - D_8009D708[0]) / D_8009D6D8 + 1;
        D_8009D650[0] = 0;
    } else {
        D_8009D678[0] = (D_8009D708[0] - D_8009D710[0]) / D_8009D6D8 + 1;
        D_8009D650[0] = 1;
    }
    if (D_8009D708[1] < D_8009D710[1]) {
        D_8009D678[1] = (D_8009D710[1] - D_8009D708[1]) / D_8009D6D8 + 1;
        MODE_Y = 0;
    } else {
        D_8009D678[1] = (D_8009D708[1] - D_8009D710[1]) / D_8009D6D8 + 1;
        MODE_Y = 1;
    }
    if (D_8009D708[2] > D_8009D710[2]) {
        D_8009D678[2] = (D_8009D708[2] - D_8009D710[2]) / D_8009D6D8;
    } else {
        D_8009D678[2] = (D_8009D710[2] - D_8009D708[2]) / D_8009D6D8;
    }
}

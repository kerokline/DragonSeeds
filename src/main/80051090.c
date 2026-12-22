#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    void *super;
    void *sub;
} GsCOORDINATE2;

typedef struct {
    s16 vx, vy, vz;
    s16 pad;
} SVECTOR;

void GsInitCoordinate2(s32 super, GsCOORDINATE2 *c);

extern u8 D_8009D650[2];
#ifdef VERSION_JP
/* JP keeps the second mode byte apart from the first. */
extern u8 D_80060200_jp;
#define MODE_Y D_80060200_jp
#else
#define MODE_Y D_8009D650[1]
#endif
extern s16 D_8009D678[3];
extern GsCOORDINATE2 D_8009D680;
extern SVECTOR D_8009D6D0;
extern u16 D_8009D6D8;
extern s16 D_8009D708[3];
extern s16 D_8009D710[3];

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

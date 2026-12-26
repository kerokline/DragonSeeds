#include "common.h"
#include "exe.h"

/* One source file of the game: the flying object of the special training. The
 * functions are in the order of the source file, which is the order on JP. On
 * US, -O3 puts the small functions at the end, in the order of their first
 * declaration: that is the order of the prototypes below (docs/exe-files.md).
 * Do not change either order. */

void Shot_SetPath(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, u16 frames);
s32 Shot_Step(s32 hold);
void Shot_Start(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6, u32 *data);
s32 Shot_Update(void *ot, u16 shift, s32 hold);
void Shot_InitView(s16 x, s16 y, s16 z);
void Shot_SetRotation(SVECTOR *rot, GsCOORDINATE2 *c);
void Shot_LinkModel(u32 *data);

void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void GsGetLw(GsCOORDINATE2 *c, MATRIX *m);
void GsInitCoordinate2(s32 super, GsCOORDINATE2 *c);
void GsLinkObject4(u32 *tmd, GsDOBJ2 *obj, s32 n);
void GsMapModelingData(u32 *p);
void GsSetLightMatrix(MATRIX *m);
void GsSetLsMatrix(MATRIX *m);
void GsSetProjection(s32 h);
s32 GsSetRefView2(GsRVIEW2 *view);
void GsSortObject4(GsDOBJ2 *obj, void *ot, s32 shift, void *scratch);
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);

/* JP keeps the second mode byte apart from the first, and its own frame counter
 * in place of hold. */
#ifdef VERSION_JP
#define MODE_Y D_80060200_jp
#define HOLD D_80097DF8_jp
#else
#define MODE_Y D_8009D650[1]
#define HOLD hold
#endif

/* US 0x800514A4 */
void Shot_Start(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6, u32 *data) {
    Shot_SetPath(a0, a1, a2, a3, a4, a5, a6);
    Shot_LinkModel(data);
    Shot_InitView(a0, a1, a2);
#ifdef VERSION_JP
    D_80097DF8_jp = 0; /* JP clears its frame counter (JP 0x80097DF8). */
#endif
}

/* US 0x80051548 */
s32 Shot_Update(void *ot, u16 shift, s32 hold) {
    MATRIX m;
    s32 i;
    GsDOBJ2 *obj;

    if (D_8009D6D8 == 0 || Shot_Step(HOLD) == 0) {
        return 0;
    }
    GsSetRefView2(&D_8009D658);
    obj = D_8009D6E0;
    for (i = 0; i < D_8009D700; obj++, i++) {
        if (D_8009D6D8 == 0) {
            GsGetLw(obj->coord2, &m);
        }
        GsSetLightMatrix(&m);
        GsGetLs(obj->coord2, &m);
        GsSetLsMatrix(&m);
        GsSortObject4(obj, ot, 14 - shift, PS1_ADDR(0x1F800000));
    }
#ifdef VERSION_JP
    D_80097DF8_jp++;
    if (D_8009D6D8 != 0) {
        D_8009D6D8--;
    }
#else
    if (D_8009D6D8 != 0 && hold == 0) {
        D_8009D6D8--;
    }
#endif
    return 1;
}

/* US 0x80051688 */
void Shot_InitView(s16 x, s16 y, s16 z) {
    GsSetProjection(1000);
    D_8009D658.vpx = 0;
    D_8009D658.vpy = 0;
    D_8009D658.vpz = 2000;
    D_8009D658.vrx = x;
    D_8009D658.vry = -y;
    D_8009D658.vrz = z;
    D_8009D658.rz = 0;
    D_8009D658.super = 0;
    GsSetRefView2(&D_8009D658);
}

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

/* US 0x800512F0 */
s32 Shot_Step(s32 hold) {
#ifndef VERSION_JP /* JP does not test hold. */
    if (hold == 0)
#endif
    {
        D_8009D6D0.vx += 0x38;
        D_8009D6D0.vz += 0x71;
        if (D_8009D6D8 != 0) {
            switch (D_8009D650[0]) {
            case 0:
                D_8009D658.vrx -= D_8009D678[0];
                if (D_8009D658.vrx < D_8009D708[0]) {
                    D_8009D658.vrx = D_8009D708[0];
                }
                break;
            case 1:
                D_8009D658.vrx += D_8009D678[0];
                if (D_8009D708[0] < D_8009D658.vrx) {
                    D_8009D658.vrx = D_8009D708[0];
                }
                break;
            }
            switch (MODE_Y) {
            case 0:
                D_8009D658.vry -= D_8009D678[1];
                if (D_8009D658.vry < D_8009D708[1]) {
                    D_8009D658.vry = D_8009D708[1];
                }
                break;
            case 1:
                D_8009D658.vry += D_8009D678[1];
                if (D_8009D708[1] < D_8009D658.vry) {
                    D_8009D658.vry = D_8009D708[1];
                }
                break;
            }
            if (D_8009D658.vrz > D_8009D708[2]) {
                D_8009D680.coord.t[2] -= D_8009D678[2];
            } else {
                D_8009D680.coord.t[2] += D_8009D678[2];
            }
        }
    }
    Shot_SetRotation(&D_8009D6D0, &D_8009D680);
    return 1;
}

/* US 0x80051714 */
void Shot_SetRotation(SVECTOR *rot, GsCOORDINATE2 *c) {
    MATRIX m;

    m.t[0] = c->coord.t[0];
    m.t[1] = c->coord.t[1];
    m.t[2] = c->coord.t[2];
    RotMatrix(rot, &m);
    c->coord = m;
    c->flg = 0;
}

/* US 0x800517A0 */
void Shot_LinkModel(u32 *data) {
    s32 i;
    GsDOBJ2 *obj;

    data++;
    GsMapModelingData(data);
    data++;
    D_8009D700 = *data;
    data++;
    for (i = 0; i < D_8009D700; i++) {
        GsLinkObject4(data, &D_8009D6E0[i], i);
    }
    obj = D_8009D6E0;
    for (i = 0; i < D_8009D700; i++) {
        obj->coord2 = &D_8009D680;
        obj->attribute = 0;
        obj++;
    }
}

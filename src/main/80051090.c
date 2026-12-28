#include "common.h"
#include "exe.h"
#include "smooth.h"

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
#define MODE_Y gShotDirY
#define HOLD gShotPathFrame
#else
#define MODE_Y gShotDirs[1]
#define HOLD hold
#endif

/* US 0x800514A4 */
void Shot_Start(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6, u32 *data) {
    Shot_SetPath(a0, a1, a2, a3, a4, a5, a6);
    Shot_LinkModel(data);
    Shot_InitView(a0, a1, a2);
#ifdef VERSION_JP
    gShotPathFrame = 0; /* JP clears its frame counter (JP 0x80097DF8). */
#endif
}

/* US 0x80051548 */
s32 Shot_Update(void *ot, u16 shift, s32 hold) {
    MATRIX m;
    s32 i;
    GsDOBJ2 *obj;

    if (gShotFramesLeft == 0 || Shot_Step(HOLD) == 0) {
        return 0;
    }
    GsSetRefView2(&gShotView);
    SMOOTH_FIGHTER(1);
    obj = gShotObjs;
    for (i = 0; i < gShotObjCount; obj++, i++) {
        if (gShotFramesLeft == 0) {
            GsGetLw(obj->coord2, &m);
        }
        GsSetLightMatrix(&m);
        GsGetLs(obj->coord2, &m);
        GsSetLsMatrix(&m);
        GsSortObject4(obj, ot, 14 - shift, PS1_ADDR(0x1F800000));
    }
    SMOOTH_FIGHTER(0);
#ifdef VERSION_JP
    gShotPathFrame++;
    if (gShotFramesLeft != 0) {
        gShotFramesLeft--;
    }
#else
    if (gShotFramesLeft != 0 && hold == 0) {
        gShotFramesLeft--;
    }
#endif
    return 1;
}

/* US 0x80051688 */
void Shot_InitView(s16 x, s16 y, s16 z) {
    GsSetProjection(1000);
    gShotView.vpx = 0;
    gShotView.vpy = 0;
    gShotView.vpz = 2000;
    gShotView.vrx = x;
    gShotView.vry = -y;
    gShotView.vrz = z;
    gShotView.rz = 0;
    gShotView.super = 0;
    GsSetRefView2(&gShotView);
}

/* US 0x80051090 */
void Shot_SetPath(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, u16 frames) {
    gShotStart[0] = x0;
    gShotStart[1] = -y0;
    gShotStart[2] = z0;
    gShotEnd[0] = x1;
    gShotEnd[1] = -y1;
    gShotEnd[2] = z1;
    gShotFramesLeft = frames;
    GsInitCoordinate2(0, &gShotCoord);
    gShotRot.vx = gShotRot.vy = gShotRot.vz = 0;
    gShotCoord.coord.t[2] = gShotStart[2];
    if (gShotEnd[0] < gShotStart[0]) {
        gShotSteps[0] = (gShotStart[0] - gShotEnd[0]) / gShotFramesLeft + 1;
        gShotDirs[0] = 0;
    } else {
        gShotSteps[0] = (gShotEnd[0] - gShotStart[0]) / gShotFramesLeft + 1;
        gShotDirs[0] = 1;
    }
    if (gShotEnd[1] < gShotStart[1]) {
        gShotSteps[1] = (gShotStart[1] - gShotEnd[1]) / gShotFramesLeft + 1;
        MODE_Y = 0;
    } else {
        gShotSteps[1] = (gShotEnd[1] - gShotStart[1]) / gShotFramesLeft + 1;
        MODE_Y = 1;
    }
    if (gShotEnd[2] > gShotStart[2]) {
        gShotSteps[2] = (gShotEnd[2] - gShotStart[2]) / gShotFramesLeft;
    } else {
        gShotSteps[2] = (gShotStart[2] - gShotEnd[2]) / gShotFramesLeft;
    }
}

/* US 0x800512F0 */
s32 Shot_Step(s32 hold) {
#ifndef VERSION_JP /* JP does not test hold. */
    if (hold == 0)
#endif
    {
        gShotRot.vx += 0x38;
        gShotRot.vz += 0x71;
        if (gShotFramesLeft != 0) {
            switch (gShotDirs[0]) {
            case 0:
                gShotView.vrx -= gShotSteps[0];
                if (gShotView.vrx < gShotEnd[0]) {
                    gShotView.vrx = gShotEnd[0];
                }
                break;
            case 1:
                gShotView.vrx += gShotSteps[0];
                if (gShotEnd[0] < gShotView.vrx) {
                    gShotView.vrx = gShotEnd[0];
                }
                break;
            }
            switch (MODE_Y) {
            case 0:
                gShotView.vry -= gShotSteps[1];
                if (gShotView.vry < gShotEnd[1]) {
                    gShotView.vry = gShotEnd[1];
                }
                break;
            case 1:
                gShotView.vry += gShotSteps[1];
                if (gShotEnd[1] < gShotView.vry) {
                    gShotView.vry = gShotEnd[1];
                }
                break;
            }
            if (gShotView.vrz > gShotEnd[2]) {
                gShotCoord.coord.t[2] -= gShotSteps[2];
            } else {
                gShotCoord.coord.t[2] += gShotSteps[2];
            }
        }
    }
    Shot_SetRotation(&gShotRot, &gShotCoord);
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
    gShotObjCount = *data;
    data++;
    for (i = 0; i < gShotObjCount; i++) {
        GsLinkObject4(data, &gShotObjs[i], i);
    }
    obj = gShotObjs;
    for (i = 0; i < gShotObjCount; i++) {
        obj->coord2 = &gShotCoord;
        obj->attribute = 0;
        obj++;
    }
}

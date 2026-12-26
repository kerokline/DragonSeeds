#include "vs.h"

void GsInitCoordinate2(GsCOORDINATE2 *super, GsCOORDINATE2 *c);
s32 rcos(s32 arg0);
s32 rsin(s32 arg0);
void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void SetDrawArea(ClipArea *arg0, Rect *arg1);
void AddPrim(u32 *arg0, ClipArea *arg1);

/* US 0x800C0264. JP (JP disc) sets the rect fields in field order: x, y,
   w, h. The effect is the same. */
void Battle_ClipFloorToHorizon(void) {
    MATRIX v;
    GsCOORDINATE2 m;
    s32 a;
    s32 c;

    GsInitCoordinate2(0, &m);
    c = rcos(gBattleState[5] + 0x800);
    m.coord.t[1] = 0x104;
    m.coord.t[0] = ((c * 0x10CC) >> 12) + gCamLine.unkC;
    m.coord.t[2] = ((rsin(gBattleState[5] + 0x800) * 0x10CC) >> 12) + gCamLine.unk14;
    GsGetLs(&m, &v);
    if (v.t[2] != 0) {
        a = v.t[1] * 500 / v.t[2];
    } else {
        a = gBattleState[7];
    }
    if (a < -120) {
        a = -120;
    }
    if (a > 120) {
        a = 120;
    }
    gBattleState[7] = a;
    gClipRect.x = 0;
#ifdef VERSION_JP
    /* REFACTOR(view): a cast without const: with const, JP moves the load. */
    gClipRect.y = *(u16 *)&gScreenBufferTops[gActiveBuffer][0] + a + 120;
#endif
    gClipRect.w = 320;
    gClipRect.h = 120 - a;
#ifndef VERSION_JP
    gClipRect.y = gScreenBufferTops[gActiveBuffer][0] + a + 120;
#endif
    SetDrawArea(&gHorizonClipPrims[gActiveBuffer], &gClipRect);
    AddPrim((u32 *)gOt0[gActiveBuffer].org + gOt2Point + 1, &gHorizonClipPrims[gActiveBuffer]);
    gClipRect.x = 0;
#ifdef VERSION_JP
    /* REFACTOR(view): a cast without const: with const, JP moves the load. */
    gClipRect.y = *(u16 *)&gScreenBufferTops[gActiveBuffer][0];
#endif
    gClipRect.w = 320;
    gClipRect.h = 240;
#ifndef VERSION_JP
    gClipRect.y = gScreenBufferTops[gActiveBuffer][0];
#endif
    SetDrawArea(&gScreenClipPrims[gActiveBuffer], &gClipRect);
    AddPrim((u32 *)gOt0[gActiveBuffer].org + gOt2Point - 1, &gScreenClipPrims[gActiveBuffer]);
}

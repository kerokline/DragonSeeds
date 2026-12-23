#include "common.h"
#include "exe.h"

s32 GsSetRefView2(GsRVIEW2 *view);

s32 Shot_Step(s32 hold);
void GsGetLw(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLightMatrix(MATRIX *m);
void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLsMatrix(MATRIX *m);
void GsSortObject4(GsDOBJ2 *obj, void *ot, s32 shift, void *scratch);
#ifdef VERSION_JP
/* JP keeps its own frame counter in place of hold. */
#define HOLD D_80097DF8_jp
#else
#define HOLD hold
#endif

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

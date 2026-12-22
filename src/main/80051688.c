#include "common.h"
#include "exe.h"

void GsSetProjection(s32 h);
s32 GsSetRefView2(GsRVIEW2 *view);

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

#include "common.h"

typedef struct {
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    void *super;
} GsRVIEW2;

void func_800372F0(s32 h);
s32 func_80037F40(GsRVIEW2 *view);
extern GsRVIEW2 D_8009D658;

/* US 0x80051688 */
void func_80051688(s16 x, s16 y, s16 z) {
    func_800372F0(1000);
    D_8009D658.vpx = 0;
    D_8009D658.vpy = 0;
    D_8009D658.vpz = 2000;
    D_8009D658.vrx = x;
    D_8009D658.vry = -y;
    D_8009D658.vrz = z;
    D_8009D658.rz = 0;
    D_8009D658.super = 0;
    func_80037F40(&D_8009D658);
}

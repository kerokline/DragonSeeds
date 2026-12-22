#include "common.h"
#include "exe.h"

void Coord_SetRotation(SVECTOR *r, GsCOORDINATE2 *c);
void Model_PoseAndDraw(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4);

/* US 0x80019E44 */
void Model_Draw(s32 i, s32 hold) {
    Coord_SetRotation(&gModelRots[i], &gModelCoords[i]);
    Model_PoseAndDraw(gModelAnims[i].unk0, gModelAnims[i].unk4, D_80051EEC[i], D_80051EFC[i], i);
#ifdef VERSION_JP
    if (hold == 0) { /* JP does not test gPadPaused. */
#else
    if (hold == 0 && gPadPaused == 0) {
#endif
        if (++gModelAnims[i].unk4 >= gModelAnims[i].unk8) {
            gModelAnims[i].unk4 = 0;
        }
    }
}

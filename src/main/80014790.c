#include "common.h"
#include "exe.h"

void GsSortBoxFill(GsBOXF *p, GsOT *t, s32 arg2);

/* US 0x80014790: step the screen fade. The case 1 test of unk6 jumps past
 * the D_8008A756 test after the switch: retail does this jump, and GCC
 * does not find it from an if/else. */
void Fade_Update(void) {
    GsBOXF *p = &D_800884F0;
    FadeState *f = &gFade;

    if (f->unk2 != 0) {
        D_800884E4 = (u8)D_800884E4;
        D_800884F0.attribute = f->unk8;
        f->unk6 = 1;
        f->unk2 = 0;
        f->unk10 = 1;
    }
    switch (f->unk10) {
    case 0:
        break;
    case 1:
        if (f->unk6 == 0) {
            goto chk;
        }
        if (gFade.unk0 == 0) {
            gNowLoading = 0;
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                D_800884E4 -= f->unk4;
            }
            if (D_800884E4 <= 0) {
                f->unk10 = 2;
                D_800884E4 = 0;
            }
        } else {
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                D_800884E4 += f->unk4;
            }
            if (D_800884E4 >= 0xFF) {
                f->unk10 = 2;
                D_800884E4 = 0xFF;
            }
        }
        break;
    case 2:
        f->unk6 = 0;
        f->unk10 = 0;
        D_8008A760 = 0;
        break;
    default:
        D_8008A760 = 0;
        break;
    }
    if (D_8008A756 == 0) {
    chk:
        if (gFade.unk0 == 0) {
            return;
        }
    }
    p->r = D_800884E4;
    p->g = D_800884E4;
    p->b = D_800884E4;
    switch (D_8008A75C) {
    case 0:
        GsSortBoxFill(p, &gOt0[D_8008A95C], 0);
        break;
    case 1:
        GsSortBoxFill(p, &gOt1[D_8008A95C], 0);
        break;
    case 2:
        GsSortBoxFill(p, &gOt2[D_8008A95C], 0);
        break;
    case 3:
        GsSortBoxFill(p, &gOt3[D_8008A95C], 0);
        break;
    }
}

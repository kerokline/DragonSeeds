#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

void func_8001B5A4(s16 arg0, s16 arg1, s16 arg2, GsSPRITE *sp);
void func_80035610(GsSPRITE *sp, u8 *ot, s32 pri);
extern GsSPRITE D_800937C8;
extern u8 D_8008A7B0[][20];
extern s16 D_800972FC;

/* US 0x8001B7A4 */
void func_8001B7A4(s16 arg0, s32 arg1, s32 arg2) {
#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    func_8001B5A4(arg0, arg1, arg2, &D_800937C8);
    func_80035610(&D_800937C8, D_8008A7B0[D_800972FC], 0);
#else
    if (arg0 != 0xFA0) {
        if (arg0 < 0x5AD) {
            func_8001B5A4(arg0, arg1, arg2, &D_800937C8);
        } else {
            func_8001B5A4(arg0, arg1, arg2 + 2, &D_800937C8);
        }
        func_80035610(&D_800937C8, D_8008A7B0[D_800972FC], 0);
    }
#endif
}

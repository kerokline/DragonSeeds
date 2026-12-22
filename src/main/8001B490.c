#include "common.h"

typedef struct {
    u8 unk0[0x24];
} GsSPRITE;

typedef struct {
    u8 unk0[0x14];
} GsOT;

void Text_SetGlyphSprite(s16 id, s16 x, s16 y, GsSPRITE *sp);
void func_80035610(GsSPRITE *sp, GsOT *ot, s32 pri);
extern GsSPRITE gTextSprite;
extern GsOT gOt0[];
extern GsOT gOt1[];
extern GsOT gOt2[];
extern GsOT gOt3[];
extern s16 D_800972FC;

/* US 0x8001B490 */
void Text_DrawGlyph(s16 id, s16 x, s16 y, u32 mode) {
    s32 pri;
    u32 sel;

#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    Text_SetGlyphSprite(id, x, y, &gTextSprite);
#else
    if (id == 0xFA0) {
        return;
    }
    if (id < 0x5AD) {
        Text_SetGlyphSprite(id, x, y, &gTextSprite);
    } else {
        Text_SetGlyphSprite(id, x, y + 2, &gTextSprite);
    }
#endif
    sel = mode >> 16;
    pri = mode & 0xF;
    switch (sel) {
    case 0:
        func_80035610(&gTextSprite, &gOt0[D_800972FC], pri);
        break;
    case 1:
        func_80035610(&gTextSprite, &gOt1[D_800972FC], pri);
        break;
    case 2:
        func_80035610(&gTextSprite, &gOt2[D_800972FC], pri);
        break;
    case 3:
        func_80035610(&gTextSprite, &gOt3[D_800972FC], pri);
        break;
    }
}

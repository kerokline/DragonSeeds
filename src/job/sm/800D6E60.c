#include "sm.h"

/* Functions in the US exe. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D6E60 */
void Dlg_DrawNextIcon(void) {
    Unk24 *p = &gDlgNextIconSprite;

    p->h = p->w = 0x10;
    p->v = 0x90;
    p->x = 8 + WIDE_TEXT_MORE;
    p->y = 0x58;
    p->u = (gFrameCount * 2 & 0x10) - 0x20;
    WIDE_ANCHOR(WIDE_LEFT);
    GsSortSprite(p, &gOt1[gActiveBuffer], 1);
    WIDE_ANCHOR(WIDE_CENTER);
}

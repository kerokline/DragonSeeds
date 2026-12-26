#include "sm.h"

/* Functions in the US exe. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800BFAE4 */
void Dlg_DrawPageIconIfMore(s32 arg0) {
    if (gDlgTextHasMore != 0) {
        gSprites[arg0].u = (gFrameCount * 2 & 0x10) - 0x20;
        gSprites[arg0].v = 0x90;
        gSprites[arg0].x = 8 + WIDE_TEXT_MORE;
        gSprites[arg0].y = 0x58;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&gSprites[arg0], &gOt0[gActiveBuffer], 1);
        WIDE_ANCHOR(WIDE_CENTER);
    }
}

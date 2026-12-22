#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 gDlgTextHasMore;

/* US 0x800BFAE4 */
void Dlg_DrawPageIconIfMore(s32 arg0) {
    if (gDlgTextHasMore != 0) {
        gSprites[arg0].u = (gFrameCount * 2 & 0x10) - 0x20;
        gSprites[arg0].v = 0x90;
        gSprites[arg0].x = 8;
        gSprites[arg0].y = 0x58;
        GsSortSprite(&gSprites[arg0], &gOt0[D_800972FC], 1);
    }
}

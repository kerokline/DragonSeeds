#include "dm.h"

void GsSortSprite(GsSPRITE *, GsOT *, s32);

/* US 0x800A6FD8 (JOB/DM.X) */
void Dlg_DrawPageIcon(s32 arg0) {
    if (gDlgWork.unk1C != 0) {
        gSprites[arg0].u = ((gFrameCount * 2) & 0x10) - 0x20;
        gSprites[arg0].v = 0x90;
        gSprites[arg0].x = 8;
        gSprites[arg0].y = 0x58;
        GsSortSprite(&gSprites[arg0], &gOt0[gActiveBuffer], 1);
    }
}

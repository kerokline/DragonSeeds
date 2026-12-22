#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 D_8010DB20;

/* US 0x800D6E60 */
void Dlg_DrawNextIcon(void) {
    Unk24 *p = &D_8010DB20;

    p->h = p->w = 0x10;
    p->v = 0x90;
    p->x = 8;
    p->y = 0x58;
    p->u = (gFrameCount * 2 & 0x10) - 0x20;
    GsSortSprite(p, &gOt1[D_800972FC], 1);
}

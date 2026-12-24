#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);
void Sprite_Set(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);
void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);

/* US 0x80014E6C */
void Load_O1(void) {
    s32 i;

    if (gStoryState.s.unk2 != 0) {
        Sprite_Set(8, 2, 0x1C0, 0, 0x02000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        Sprite_Set(9, 2, 0x2C0, 0, 0x02000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this flag. */
#endif
        File_Load(D_800100CC, PS1_ADDR(gOverlayBase));
        gStoryState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gStoryState.w = 0x10005;
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
    }
}

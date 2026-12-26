#include "dm.h"

void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* US 0x800A5B1C (JOB/DM.X) */
void NameEntry_Reset(void) {
    s32 i;

#ifdef VERSION_JP
    /* JP: other texture places, and 16-pixel glyphs. */
    Sprite_Set(0, 0, 0x380, 0x188, 0, 0, 0, 0x20, 0x20, 0, 0x88, 0x380, 0x1EC);
    Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x10, 0x10, 0xE0, 0x80, 0x380, 0x1E4);
    Sprite_Set(3, 0, 0x300, 0x100, 0, 0, 0, 0x10, 0x10, 0xF0, 0x80, 0x380, 0x1E4);
#else
    Sprite_Set(0, 0, 0x3B0, 0x188, 0, 0, 0, 0x20, 0x20, 0xC0, 0, 0x380, 0x1EC);
    Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xE8, 0x80, 0x380, 0x1E4);
    Sprite_Set(3, 0, 0x300, 0x100, 0, 0, 0, 8, 0x10, 0xF8, 0x80, 0x380, 0x1E4);
#endif
    for (i = 3; i >= 0; i--) {
        /* REFACTOR(view): the loop clears the members as an array. */
        ((s32 *)&gNameEntryCursor)[i] = 0;
    }
    for (i = NAME_CODES - 1; i >= 0; i--) {
        gPlayerNameCodes[i] = 0;
    }
    gPlayerNameString = gBlankNameString;
}

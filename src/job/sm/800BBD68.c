#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800BBD68 */
void Training_DrawProgramPicture(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 f;

    /* The picture comes in from behind the trainer, who is at the right edge. */
    WIDE_DO(arg1 += arg1 * WIDE_COLUMNS / 200;);
    SMOOTH_SLIDE(19 + arg0, arg1, arg2);
    switch (arg0) {
    case 0:
        arg1 += 0x78;
        arg2 += 0x30;
        f = (gFrameCount >> 1) % 6;
        for (i = 0; i < 3; i++) {
            Sprite_Set(5, 0, 0x280, 0xA0, 0x40000000, arg1 + i * 32, arg2 + ((i + 1) & 1) * 8,
                          0x18, 0x18, f * 0x18, 0xA0, 0x3A0, 0x1E6);
            GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
            f++;
            f &= 7;
        }
        Sprite_Set(5, 0, 0x280, 0xA0, 0, arg1 + 8, arg2 + 0x20, 8, 0x38, 0, 0xB8, 0x3A0, 0x1E7);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x280, 0xA0, 0, arg1 + 0x20, arg2 + 0x18, 0x18, 0x40, 8, 0xB8, 0x3A0, 0x1E7);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x280, 0xA0, 0, arg1 + 0x48, arg2 + 0x20, 0x10, 0x38, 0x20, 0xB8, 0x3A0, 0x1E7);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x280, 0xA0, 0, arg1, arg2 + 0x50, 0x58, 0x28, 0x30, 0xB8, 0x3A0, 0x1E8);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        break;
    case 1:
        arg1 += 0x80;
        arg2 += 0x18;
        Sprite_Set(5, 0, 0x300, 0, 0, arg1, arg2, 0xB0, 0x10, 0, 0x98, 0x3B0, 0x1E0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0, arg1, arg2 + 0x78, 0xB0, 0x10, 0, 0x88, 0x3B0, 0x1E0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0, arg1 + 0xA8, arg2 + 0x10, 8, 0x68, 0xB0, 0, 0x3B0, 0x1E0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0, arg1, arg2 + 0x10, 8, 0x68, 0xB8, 0, 0x3B0, 0x1E0);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 8, 0x28, 0x28, 0xC0, 0x28, 0x3B0, 0x1E2);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 0x30, 0x28, 0x28, 0xC0, 0x50, 0x3B0, 0x1E4);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 0x58, 0x28, 0x28, 0xC0, 0x78, 0x3B0, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0, 0, arg1, arg2, 0xB0, 0x88, 0, 0, 0x3B0, 0x1E3);
        GsSortSprite(&gSprites[5], &gOt2[gActiveBuffer], 1);
        break;
    }
    SMOOTH_SLIDE_END();
}

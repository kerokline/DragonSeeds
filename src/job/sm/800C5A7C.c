#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void Sprite_Init(Unk24 *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk4;

/* US steps the scroll only when gPadPaused is 0. JP always steps it. */
#ifdef VERSION_JP
#define STEP_ON 1
#else
#define STEP_ON (gPadPaused == 0)
#endif

/* US 0x800C5A7C */
s32 Ending_ScrollText(Unk4 *arg0) {
    s16 i = 0;

    if (STEP_ON) {
        gEndingScroll += 6;
    }
    SMOOTH_PLACE(2046, 0, gEndingScroll);
    for (; arg0[i].unk0 + arg0[i].unk2 != 0; i++) {
        Sprite_Init(&D_8010DB48, 0x50000000, arg0[i].unk0, 0, arg0[i].unk2 * 24,
                      0x3A0, 0x1E0);
        D_8010DB48.w = 0x100;
        D_8010DB48.h = 0x18;
        D_8010DB48.x = -0x80;
        D_8010DB48.y = gEndingStripY[i] - (gEndingScroll >> 4);
        if (STEP_ON) {
            if (gEndingStripY[i] - (gEndingScroll >> 4) < -0x18 && gEndingStripBright[i] != 0) {
                gEndingStripBright[i]--;
            } else if (gEndingStripY[i] - (gEndingScroll >> 4) < 0x30 &&
                       gEndingStripBright[i] < 0xFE) {
                gEndingStripBright[i]++;
            }
        }
        D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = gEndingStripBright[i];
        if (D_8010DB48.y >= -0x77 && D_8010DB48.y < 0x78 && arg0[i].unk0 != 0) {
            SMOOTH_SPRITE(&D_8010DB48, i, 0);
            SMOOTH_FINE(0, -((gEndingScroll & 15) << 8));
            GsSortFastSprite(&D_8010DB48, &gOt2[gActiveBuffer], 1);
        }
    }
    return D_8010DB48.y < -0x87;
}

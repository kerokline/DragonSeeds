#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

typedef struct {
    u16 unk0;
    u16 unk2;
} Unk4;

extern s32 gPadPaused;
extern s32 gEndingScroll;
extern Unk24 D_8010DB48;
extern s16 D_8010D2E0[];
extern s16 D_8010D300[];
extern s16 D_800972FC;
extern u8 gOt2[][20];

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
    for (; arg0[i].unk0 + arg0[i].unk2 != 0; i++) {
        func_800D6FCC(&D_8010DB48, 0x50000000, arg0[i].unk0, 0, arg0[i].unk2 * 24,
                      0x3A0, 0x1E0);
        D_8010DB48.unk8 = 0x100;
        D_8010DB48.unkA = 0x18;
        D_8010DB48.unk4 = -0x80;
        D_8010DB48.unk6 = D_8010D2E0[i] - (gEndingScroll >> 4);
        if (STEP_ON) {
            if (D_8010D2E0[i] - (gEndingScroll >> 4) < -0x18 && D_8010D300[i] != 0) {
                D_8010D300[i]--;
            } else if (D_8010D2E0[i] - (gEndingScroll >> 4) < 0x30 &&
                       D_8010D300[i] < 0xFE) {
                D_8010D300[i]++;
            }
        }
        D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = D_8010D300[i];
        if (D_8010DB48.unk6 >= -0x77 && D_8010DB48.unk6 < 0x78 && arg0[i].unk0 != 0) {
            GsSortFastSprite(&D_8010DB48, gOt2[D_800972FC], 1);
        }
    }
    return D_8010DB48.unk6 < -0x87;
}

#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);

/* A block with no alignment (it is copied with lwl/lwr). It is 0x1F bytes on
 * US and 0x11 bytes on JP. */
typedef struct {
#ifdef VERSION_JP
    u8 unk0[0x11];
#else
    u8 unk0[0x1F];
#endif
} Unk1F;

/* Screen positions and buffer sizes that differ between the regions. */
#ifdef VERSION_JP
#define DIGIT_X 0xE0
#define BUF_LEN 8
#define DIGIT_W 0x10
#else
#define DIGIT_X 0xE8
#define BUF_LEN 16
#define DIGIT_W 8
#endif

extern s32 D_8010D160[4];
extern s16 gNameEntryText[BUF_LEN];
extern Unk1F D_8010D1A0;
extern Unk1F D_8009E050;

/* US 0x800BCD6C */
void func_800BCD6C(void) {
    s32 i;

    #ifdef VERSION_JP
    func_8001AE4C(0, 0, 0x380, 0x188, 0, 0, 0, 0x20, 0x20, 0, 0x88, 0x380, 0x1EC);
#else
    func_8001AE4C(0, 0, 0x3B0, 0x188, 0, 0, 0, 0x20, 0x20, 0xC0, 0, 0x380, 0x1EC);
#endif
    func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, DIGIT_W, 0x10, DIGIT_X, 0x80, 0x380, 0x1E4);
    func_8001AE4C(3, 0, 0x300, 0x100, 0, 0, 0, DIGIT_W, 0x10, DIGIT_X + 0x10, 0x80, 0x380, 0x1E4);
    for (i = 3; i >= 0; i--) {
        D_8010D160[i] = 0;
    }
    for (i = BUF_LEN - 1; i >= 0; i--) {
        gNameEntryText[i] = 0;
    }
    D_8010D1A0 = D_8009E050;
}

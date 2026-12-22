#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void Gfx_InitView(void);
extern SPair gStoryState;
extern s16 D_80084344;
extern u8 gNowLoading;

/* US 0x8001BB54 */
void StoryMode_RunBattle(void) {
    if (gStoryState.unk2 != 0) {
        gStoryState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        *(s32 *)&gStoryState = 0x10007;
        Gfx_InitView();
        gNowLoading = 1;
    }
}

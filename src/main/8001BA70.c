#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void Gfx_InitView(void);
extern SPair gStoryState;
extern s16 D_80084344;

/* US 0x8001BA70 */
void StoryMode_RunFirstBattle(void) {
    if (gStoryState.unk2 != 0) {
        gStoryState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        *(s32 *)&gStoryState = 0x10004;
        Gfx_InitView();
    }
}

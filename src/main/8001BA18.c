#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 Load_Vs(void);
extern SPair gStoryState;
extern s32 D_8008A748;

/* US 0x8001BA18 */
void StoryMode_LoadFirstBattle(void) {
    if (gStoryState.unk2 != 0) {
        D_8008A748 = 1;
        gStoryState.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        *(s32 *)&gStoryState = 0x10003;
    }
}

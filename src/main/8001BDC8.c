#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gMode;
extern SPair gStoryState;
extern void (*D_8005232C[])(void);
extern void (*D_80093848)(void);

/* US 0x8001BDC8 */
void StoryMode_Run(void) {
    if (gMode.unk2 != 0) {
        *(s32 *)&gStoryState = 0x10000;
        gMode.unk2 = 0;
    }
    D_80093848 = D_8005232C[gStoryState.unk0];
    D_80093848();
}

#include "common.h"

extern s32 gAttractSkip[2];
extern s32 gMode;

/* US 0x8001BDA4 */
void Mode_Start(void) {
    gAttractSkip[0] = 0;
    gAttractSkip[1] = 0;
    gMode = 0x10001;
}

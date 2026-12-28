#include "sm.h"
#include "smooth.h"

/* Functions in the US JOB/SM.X overlay. */
void Lab_RunRoom(void);

/* US 0x800D7184 */
void Lab_Run(void) {
    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        gSmScene.s.unk2 = 0;
        gLabRoom = 0x80000000;
    }
    Lab_RunRoom();
#ifdef VERSION_JP
    gShopFrameCount++;
#else
    if (gPadPaused == 0) {
        gShopFrameCount++;
    }
#endif
}

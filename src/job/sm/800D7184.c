#include "common.h"
#include "exe.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void Lab_RunRoom(void);

extern s32 gLabRoom;
extern s32 gShopFrameCount;

/* US 0x800D7184 */
void Lab_Run(void) {
    if (D_8008A778.s.unk2 != 0) {
        D_8008A778.s.unk2 = 0;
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

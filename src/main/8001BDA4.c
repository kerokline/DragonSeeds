#include "common.h"
#include "exe.h"

/* US 0x8001BDA4 */
void Mode_Start(void) {
    gAttractSkip.attractSkip = 0;
    gAttractSkip.returnToTitleMenu = 0;
    gMode.w = 0x10001;
}

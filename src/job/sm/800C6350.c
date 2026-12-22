#include "common.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void File_Load(void *arg0, void *arg1);

extern u8 D_8009E0E4[];
extern u8 gEndingStep;

/* US 0x800C6350 */
void Ending_Load(void) {
    Fade_Start(0x10000, 0x20, 0x50000000, 0);
    File_Load(D_8009E0E4, (void *)0x80160000);
    gEndingStep = 0;
}

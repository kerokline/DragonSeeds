#include "dm.h"

void printf(char *, ...);

/* US 0x800A8904 (JOB/DM.X) */
void Movie_WaitFrame(MovieWork *arg0) {
    volatile s32 i = 0x800000;

    while (arg0->unk34 == 0) {
        i--;
        if (i == 0) {
            printf(gMovieTimeoutText);
            arg0->unk34 = 1;
            arg0->unk28 = arg0->unk28 == 0;
            arg0->unk2C.x = arg0->unk18[arg0->unk28].x;
            arg0->unk2C.y = arg0->unk18[arg0->unk28].y;
        }
    }
    arg0->unk34 = 0;
}

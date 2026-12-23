#include "dm.h"

void *Movie_NextFrame(MovieWork *);
void Mdec_DecodeVlc(void *, void *);
void StFreeRing(void *);

/* US 0x800A8880 (JOB/DM.X) */
void Movie_UnpackFrame(MovieWork *arg0) {
    s32 i;
    void *r;

    i = 0x800000;
    while (1) {
        r = Movie_NextFrame(arg0);
        if (r != 0) {
            break;
        }
        if (--i == 0) {
            return;
        }
    }
    arg0->unk8 = arg0->unk8 == 0;
    Mdec_DecodeVlc(r, arg0->unk0[arg0->unk8]);
    StFreeRing(r);
}

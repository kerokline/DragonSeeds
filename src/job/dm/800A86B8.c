#include "dm.h"

void Mdec_StartDecode(void *, s32);
void Mdec_ReceiveImage(void *, s32);
void Movie_UnpackFrame(MovieWork *);
void Movie_WaitFrame(MovieWork *, s32);

/* US 0x800A86B8 (JOB/DM.X) */
void Movie_DecodeFrame(void) {
    MovieWork *s = &gMovie;

    Mdec_StartDecode(s->unk0[s->unk8], 3);
    Mdec_ReceiveImage(s->unkC[s->unk14], (s->unk2C.w * s->unk2C.h) / 2);
    Movie_UnpackFrame(s);
    Movie_WaitFrame(s, 0);
}

#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 unk8;
    s32 unkC[2];
    s32 unk14;
    s32 unk18[6];
    s16 unk30;
    s16 unk32;
} S2880;

extern S2880 gMovie;
void Mdec_StartDecode(s32, s32);
void Mdec_ReceiveImage(s32, s32);
void Movie_UnpackFrame(S2880 *);
void Movie_WaitFrame(S2880 *, s32);

/* US 0x800A86B8 (JOB/DM.X) */
void Movie_DecodeFrame(void) {
    S2880 *s = &gMovie;

    Mdec_StartDecode(s->unk0[s->unk8], 3);
    Mdec_ReceiveImage(s->unkC[s->unk14], (s->unk30 * s->unk32) / 2);
    Movie_UnpackFrame(s);
    Movie_WaitFrame(s, 0);
}

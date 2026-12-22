#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 unk8;
} S8880;

s32 Movie_NextFrame(S8880 *);
void Mdec_DecodeVlc(s32, s32);
void func_8002FEB0(s32);

/* US 0x800A8880 (JOB/DM.X) */
void Movie_UnpackFrame(S8880 *arg0) {
    s32 i;
    s32 r;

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
    func_8002FEB0(r);
}

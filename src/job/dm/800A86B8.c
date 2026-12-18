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

extern S2880 D_800C2880;
void func_800A8C80(s32, s32);
void func_800A8CFC(s32, s32);
void func_800A8880(S2880 *);
void func_800A8904(S2880 *, s32);

/* US 0x800A86B8 (JOB/DM.X) */
void func_800A86B8(void) {
    S2880 *s = &D_800C2880;

    func_800A8C80(s->unk0[s->unk8], 3);
    func_800A8CFC(s->unkC[s->unk14], (s->unk30 * s->unk32) / 2);
    func_800A8880(s);
    func_800A8904(s, 0);
}

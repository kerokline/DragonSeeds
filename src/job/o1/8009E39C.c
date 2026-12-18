#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} D_8009E708_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} D_8009E738_t;

extern s32 D_8005ACA8;
extern D_8009E708_t D_8009E708;
extern D_8009E738_t D_8009E738;
extern s32 D_8008A774;

s32 func_800149F4(s32 arg0);

/* US 0x8009E39C (JOB/O1.X) */
void func_8009E39C(void) {
    s32 t;

#ifndef VERSION_JP
    /* JP has no test of D_8005ACA8. */
    if (D_8005ACA8 == 0) {
#endif
        if (D_8009E708.unk8 != D_8009E708.unkC && D_8009E708.unk14 == 0) {
            D_8009E738_t *p;
            t = D_8008A774 & 3;
            if (t == 0) {
                s32 v;
                p = &D_8009E738;
                v = p->unk8 + 1;
                t = v & 0xF;
                p->unk8 = v;
                if (t >= 3) {
                    p->unk8 = 0;
                }
            }
        } else {
            D_8009E738_t *q;
            t = D_8008A774 & 3;
            if (t == 0) {
                q = &D_8009E738;
                q->unk8 = 0;
                if (func_800149F4(0x14) == 0) {
                    q->unk8 = 0x10;
                }
            }
        }
#ifndef VERSION_JP
    }
#endif
}

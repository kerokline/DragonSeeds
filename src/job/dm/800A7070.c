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
} D_800C2658_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} D_800C2708_t;

extern s32 D_8005ACA8;
extern D_800C2658_t D_800C2658;
extern D_800C2708_t D_800C2708;
extern s32 D_8008A774;

s32 func_800149F4(s32 arg0);

/* US 0x800A7070 (JOB/DM.X). The same code as JOB/O1.X 0x8009E39C. */
void func_800A7070(void) {
    s32 t;

#ifndef VERSION_JP
    /* JP has no test of D_8005ACA8. */
    if (D_8005ACA8 == 0) {
#endif
        if (D_800C2658.unk8 != D_800C2658.unkC && D_800C2658.unk14 == 0) {
            D_800C2708_t *p;
            t = D_8008A774 & 3;
            if (t == 0) {
                s32 v;
                p = &D_800C2708;
                v = p->unk8 + 1;
                t = v & 0xF;
                p->unk8 = v;
                if (t >= 3) {
                    p->unk8 = 0;
                }
            }
        } else {
            D_800C2708_t *q;
            t = D_8008A774 & 3;
            if (t == 0) {
                q = &D_800C2708;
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

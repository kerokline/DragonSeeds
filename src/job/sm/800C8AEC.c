#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers (__floatsidf, __muldf3 and others).
 * The region map gives their US exe addresses.
 */

void func_8001A6DC(s32 arg0);

typedef struct {
    /* 0x00 */ u8 unk0[0x4C];
    /* 0x4C */ s16 unk4C[18];
} Unk95C;

extern Unk95C *D_8010095C[];
extern s32 D_8010D378[];
extern s16 D_8010D380;

/* US 0x800C8AEC */
void func_800C8AEC(s16 *p, s16 a, s16 b) {
    float f;
    s16 n;
    s16 t;
    s16 q;
    u8 i;

    f = ((p[0] + p[0] * 0.01 + 1.0) * 0.04) * (a + b * 0.01);
    n = f;
    p[0] += n;
    p[1] += (s16)(f - n) * 100;
    if (p[0] >= 1000) {
        f = f - (p[0] - 999);
        p[0] = 999;
        p[1] = 99;
    }
    if (f >= 1.0f) {
        func_8001A6DC(11);
    }
    t = f;
    q = t / 10;
    if (q == 0) {
        D_8010095C[D_8010D378[D_8010D380]]->unk4C[0] = t + 0x5B6;
        D_8010095C[D_8010D378[D_8010D380]]->unk4C[1] = 0x5B0;
        for (i = 2; i < 18; i++) {
            *(D_8010095C[D_8010D378[D_8010D380]]->unk4C + i) = 0;
        }
    } else {
        D_8010095C[D_8010D378[D_8010D380]]->unk4C[0] = q + 0x5B6;
        D_8010095C[D_8010D378[D_8010D380]]->unk4C[1] = t - (s16)(f / 10.0f) * 10 + 0x5B6;
        D_8010095C[D_8010D378[D_8010D380]]->unk4C[2] = 0x5B0;
        for (i = 3; i < 18; i++) {
            *(D_8010095C[D_8010D378[D_8010D380]]->unk4C + i) = 0;
        }
    }
}

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s32 unk0[2];
    s32 unk8;
    s32 unkC[2];
    s32 unk14;
    Rect unk18[2];
    s32 unk28;
    Rect unk2C;
    s32 unk34;
} S8904;

extern char D_8009DD1C[];
void func_8004A140(char *, ...);

/* US 0x800A8904 (JOB/DM.X) */
void Movie_WaitFrame(S8904 *arg0) {
    volatile s32 i = 0x800000;

    while (arg0->unk34 == 0) {
        i--;
        if (i == 0) {
            func_8004A140(D_8009DD1C);
            arg0->unk34 = 1;
            arg0->unk28 = arg0->unk28 == 0;
            arg0->unk2C.x = arg0->unk18[arg0->unk28].x;
            arg0->unk2C.y = arg0->unk18[arg0->unk28].y;
        }
    }
    arg0->unk34 = 0;
}

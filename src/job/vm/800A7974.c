#include "common.h"

void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A7974 (JOB/VM.X) */
void Text_DrawNumberWide(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf[8];
    s32 n;
    s32 start;
    s32 i;

    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = arg0;
    Num_SplitDigits(&n, buf);
    start = 8 - arg3;
    if (start > 0) {
        for (n = 0; n < start; n++) {
            buf[n] = 0;
        }
    }
    for (n = start, i = 0; n < 8; n++, i++) {
        if (n == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 1 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 2 && buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 3 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0) {
            continue;
        }
        if (n == 4 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        if (n == 5 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 && buf[1] == 0 &&
            buf[0] == 0) {
            continue;
        }
        if (n == 6 && buf[6] == 0 && buf[5] == 0 && buf[4] == 0 && buf[3] == 0 && buf[2] == 0 &&
            buf[1] == 0 && buf[0] == 0) {
            continue;
        }
        Text_DrawGlyph(buf[n] + 0x21, arg1 + i * 16, arg2, 3);
    }
}

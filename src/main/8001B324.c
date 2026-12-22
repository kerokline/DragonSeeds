#include "common.h"

/* US 0x8001B324: split a number into eight decimal digits. */
void Num_SplitDigits(s32 *value, s32 *out) {
    s32 d[8];
    s32 i;
    s32 j;
    s32 div;

    for (i = 6; i >= 0; i--) {
        d[i] = 0;
    }
    d[7] = *value;
    if (d[7] > 99999999) {
        d[7] = 99999999;
    }
    div = 10000000;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 10; i++) {
            if (d[7] < div) {
                break;
            }
            d[7] -= div;
            d[j]++;
        }
        div /= 10;
    }
    for (i = 0; i < 8; i++) {
        out[i] = d[i];
    }
}

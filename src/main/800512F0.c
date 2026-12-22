#include "common.h"
#include "exe.h"

void Shot_SetRotation(SVECTOR *rot, GsCOORDINATE2 *c);

#ifdef VERSION_JP
/* JP keeps the second mode byte apart from the first. */
#define MODE_Y D_80060200_jp
#else
#define MODE_Y D_8009D650[1]
#endif

/* US 0x800512F0 */
s32 Shot_Step(s32 hold) {
#ifndef VERSION_JP /* JP does not test hold. */
    if (hold == 0)
#endif
    {
        D_8009D6D0.vx += 0x38;
        D_8009D6D0.vz += 0x71;
        if (D_8009D6D8 != 0) {
            switch (D_8009D650[0]) {
            case 0:
                D_8009D658.vrx -= D_8009D678[0];
                if (D_8009D658.vrx < D_8009D708[0]) {
                    D_8009D658.vrx = D_8009D708[0];
                }
                break;
            case 1:
                D_8009D658.vrx += D_8009D678[0];
                if (D_8009D708[0] < D_8009D658.vrx) {
                    D_8009D658.vrx = D_8009D708[0];
                }
                break;
            }
            switch (MODE_Y) {
            case 0:
                D_8009D658.vry -= D_8009D678[1];
                if (D_8009D658.vry < D_8009D708[1]) {
                    D_8009D658.vry = D_8009D708[1];
                }
                break;
            case 1:
                D_8009D658.vry += D_8009D678[1];
                if (D_8009D708[1] < D_8009D658.vry) {
                    D_8009D658.vry = D_8009D708[1];
                }
                break;
            }
            if (D_8009D658.vrz > D_8009D708[2]) {
                D_8009D680.coord.t[2] -= D_8009D678[2];
            } else {
                D_8009D680.coord.t[2] += D_8009D678[2];
            }
        }
    }
    Shot_SetRotation(&D_8009D6D0, &D_8009D680);
    return 1;
}

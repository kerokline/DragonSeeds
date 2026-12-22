#include "common.h"

extern u16 *gFxReadPtr;
extern u16 D_800EC040[10];

/* US 0x800ABE68 */
void Fx_ReadUvSingle(void) {
    u16 *p;

    p = gFxReadPtr;
    p++;
    gFxReadPtr = p;
    D_800EC040[0] = p[0];
    D_800EC040[1] = p[1];
    D_800EC040[2] = p[2];
    D_800EC040[3] = p[3];
    D_800EC040[4] = p[4];
    D_800EC040[5] = p[5];
    D_800EC040[6] = p[6];
    D_800EC040[7] = p[7];
    D_800EC040[8] = p[8];
    D_800EC040[9] = p[9];
}

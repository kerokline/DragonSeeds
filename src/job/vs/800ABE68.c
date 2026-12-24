#include "vs.h"

/* US 0x800ABE68 */
void Fx_ReadUvSingle(void) {
    u16 *p;

    p = gFxReadPtr;
    p++;
    gFxReadPtr = p;
    gFxUvSingle[0] = p[0];
    gFxUvSingle[1] = p[1];
    gFxUvSingle[2] = p[2];
    gFxUvSingle[3] = p[3];
    gFxUvSingle[4] = p[4];
    gFxUvSingle[5] = p[5];
    gFxUvSingle[6] = p[6];
    gFxUvSingle[7] = p[7];
    gFxUvSingle[8] = p[8];
    gFxUvSingle[9] = p[9];
}

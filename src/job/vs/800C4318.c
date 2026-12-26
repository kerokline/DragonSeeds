#include "vs.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
void GsSortPoly(POLY_FT4 *arg0, GsOT *arg1, u16 arg2);

/* US 0x800C4318 */
void Battle_DrawArenaStrip(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_FT4 *arg4, s32 arg5, s32 arg6) {
    s32 i;
    s32 x;
    s32 w;
    s32 u;

    WIDE_DO(Wide_SortStrip(arg4, arg6, arg2, arg3, arg0, arg1, &gOt3[gActiveBuffer], arg5););
    for (i = 0; i < 4; arg4++, i++, arg6 += 0x100) {
        if (arg6 >= -0x1A0 && arg6 <= 0xA0) {
            if (arg6 < -0xA0) {
                w = arg6 + 0x1A0;
                x = -0xA0;
                u = 0x100 - w;
            } else {
                w = 0x100;
                if (arg6 >= -0x5F) {
                    w = 0xA0 - arg6;
                }
                x = arg6;
                u = 0;
            }
            arg4->u1 = u + (w - 1);
            arg4->u3 = u + (w - 1);
            arg4->u0 = u;
            arg4->v0 = arg0;
            arg4->v1 = arg0;
            arg4->u2 = u;
            arg4->v2 = arg1;
            arg4->v3 = arg1;
            arg4->r0 = 0x80;
            arg4->g0 = 0x80;
            arg4->b0 = 0x80;
            arg4->x0 = x;
            arg4->y0 = arg2;
            arg4->x1 = x + w;
            arg4->y1 = arg2;
            arg4->x2 = x;
            arg4->y2 = arg3;
            arg4->x3 = x + w;
            arg4->y3 = arg3;
            GsSortPoly(arg4, &gOt3[gActiveBuffer], arg5);
        }
    }
}

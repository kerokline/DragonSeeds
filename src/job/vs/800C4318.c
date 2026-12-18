#include "common.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u8 unk0[20];
} Struct_8008A7D8;

void func_80035440(POLY_FT4 *arg0, Struct_8008A7D8 *arg1, u16 arg2);

extern s16 D_800972FC;
extern Struct_8008A7D8 D_8008A7D8[];

/* US 0x800C4318 */
void func_800C4318(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_FT4 *arg4, s32 arg5, s32 arg6) {
    s32 i;
    s32 x;
    s32 w;
    s32 u;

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
            func_80035440(arg4, &D_8008A7D8[D_800972FC], arg5);
        }
    }
}

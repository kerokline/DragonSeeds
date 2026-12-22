#include "common.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

typedef struct {
    u8 unk0[0xC];
} Unk0C;

void func_80047A30(Unk0C *arg0, RECT *rect);
extern s16 D_80097260[2];
extern s16 D_80097264[2];

/* US 0x8001AA94 */
void Gfx_SetClipAreas(Unk0C *arg0, s16 x0, s16 y0, s16 x1, s16 y1) {
    RECT rect;
    u16 i;
    s16 w;
    s16 h;

    w = x1 - x0;
    h = y1 - y0;
    for (i = 0; i < 2; i++) {
        rect.x = D_80097260[1 - i] + x0;
        rect.y = D_80097264[1 - i] + y0;
        rect.w = w;
        rect.h = h;
        func_80047A30(&arg0[i], &rect);
    }
}

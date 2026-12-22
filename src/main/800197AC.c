#include "common.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

void func_80049A40(POLY_G4 *p);
void func_800499C0(void *p, s32 abe);
void func_800499F0(void *p, s32 tge);
extern POLY_G4 D_80092078;

/* US 0x800197AC */
void Dlg_InitWindow(s32 x, s32 y, s32 w, s32 h) {
    func_80049A40(&D_80092078);
    func_800499C0(&D_80092078, 1);
    func_800499F0(&D_80092078, 1);
    D_80092078.x0 = x - 160;
    D_80092078.y0 = y - 120;
    D_80092078.x1 = x - 160 + w;
    D_80092078.y1 = y - 120;
    D_80092078.x2 = x - 160;
    D_80092078.y2 = y - 120 + h;
    D_80092078.x3 = x - 160 + w;
    D_80092078.y3 = y - 120 + h;
    D_80092078.r0 = 0;
    D_80092078.g0 = 0x32;
    D_80092078.b0 = 0x96;
    D_80092078.r1 = 0;
    D_80092078.g1 = 0x32;
    D_80092078.b1 = 0x96;
    D_80092078.r2 = 0;
    D_80092078.g2 = 0;
    D_80092078.b2 = 0;
    D_80092078.r3 = 0;
    D_80092078.g3 = 0;
    D_80092078.b3 = 0;
}

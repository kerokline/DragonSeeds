#include "common.h"
#include "exe.h"

void SetPolyG4(POLY_G4 *p);
void SetSemiTrans(void *p, s32 abe);
void SetShadeTex(void *p, s32 tge);

/* US 0x800197AC */
void Dlg_InitWindow(s32 x, s32 y, s32 w, s32 h) {
    SetPolyG4(&D_80092078);
    SetSemiTrans(&D_80092078, 1);
    SetShadeTex(&D_80092078, 1);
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

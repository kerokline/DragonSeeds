#include "common.h"
#include "exe.h"

void SetPolyG4(POLY_G4 *p);
void SetSemiTrans(void *p, s32 abe);
void SetShadeTex(void *p, s32 tge);

/* US 0x800197AC */
void Dlg_InitWindow(s32 x, s32 y, s32 w, s32 h) {
    SetPolyG4(&gDlgWindow);
    SetSemiTrans(&gDlgWindow, 1);
    SetShadeTex(&gDlgWindow, 1);
    gDlgWindow.x0 = x - 160;
    gDlgWindow.y0 = y - 120;
    gDlgWindow.x1 = x - 160 + w;
    gDlgWindow.y1 = y - 120;
    gDlgWindow.x2 = x - 160;
    gDlgWindow.y2 = y - 120 + h;
    gDlgWindow.x3 = x - 160 + w;
    gDlgWindow.y3 = y - 120 + h;
    gDlgWindow.r0 = 0;
    gDlgWindow.g0 = 0x32;
    gDlgWindow.b0 = 0x96;
    gDlgWindow.r1 = 0;
    gDlgWindow.g1 = 0x32;
    gDlgWindow.b1 = 0x96;
    gDlgWindow.r2 = 0;
    gDlgWindow.g2 = 0;
    gDlgWindow.b2 = 0;
    gDlgWindow.r3 = 0;
    gDlgWindow.g3 = 0;
    gDlgWindow.b3 = 0;
}

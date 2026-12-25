#include "common.h"
#include "exe.h"

void GsInitGraph2(u16 w, u16 h, u16 n, s32 a, s32 b);
void GsDefDispBuff2(u16 a, u16 b, u16 c, u16 d);
void GsSetFlatLight(s32 i, u8 *p);
void GsSetOrign(s32 a, s32 b);
void PutDispEnv(DISPENV *env);

/* US 0x80015520: set the screen size for a mode from the table at
 * gScreenSizes, then set up the display. The height is read after the first
 * store of the width: that order gives the retail schedule. */
void Gfx_SetScreenMode(u32 mode) {
    s32 w;
    s32 h;

    if (D_800884A8 == 0 && D_80086488 == 0) {
        return;
    }
    if (mode < 10) {
        w = gScreenSizes[mode].w;
        D_8008A828[0] = w;
        h = gScreenSizes[mode].h;
        D_8008A828[1] = w;
        D_8008A838[0] = w;
        D_8008A838[1] = w;
        gScreenCenterX = w / 2;
        D_8008A830[0] = h;
        D_8008A830[1] = h;
        D_8008A840[0] = h;
        D_8008A840[1] = h;
        D_8008A990[1] = h;
        gScreenCenterY = h / 2;
    }
    if (D_80086488 == 0) {
        D_8005AC38 = D_8008A840[0] / 480;
        GsInitGraph2(D_8008A838[0], D_8008A840[0], D_8005AC38 + 4, 0, 0);
        if (D_8005AC38 == 0) {
            GsDefDispBuff2(D_8008A980[1], D_8008A990[1], D_8008A980[0], D_8008A990[0]);
        } else {
            GsDefDispBuff2(D_8008A980[0], D_8008A990[0], D_8008A980[0], D_8008A990[0]);
        }
        GsSetFlatLight(0, (u8 *)D_8008A9D8);
        GsSetFlatLight(1, (u8 *)D_8008A9D8 + 0x10);
        GsSetFlatLight(2, (u8 *)D_8008A9D8 + 0x20);
        GsSetOrign(gScreenCenterX, gScreenCenterY);
    } else {
        D_80097278.isbg = 1;
        D_80097278.ofs[1] = 0;
        D_80097278.ofs[0] = 0;
        D_800972D8.disp.x = D_8008A980[0];
        D_800972D8.disp.y = D_8008A990[0];
        D_800972D8.disp.w = D_8008A838[0];
        D_800972D8.disp.h = D_8008A840[0];
        PutDispEnv(&D_800972D8);
    }
    D_800884A8 = 0;
}

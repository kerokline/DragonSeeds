#include "common.h"
#include "exe.h"

/* One source file of the game: the pads and the screen mode. The functions are
 * in the order of the source file, which is the order on JP. On US, -O3 puts
 * the small functions at the end, in the order of their first declaration:
 * that is the order of the prototypes below (docs/exe-files.md). Do not change
 * either order. */

void Pad_Update(u8 *pad0, u8 *pad1);
void Gfx_SetScreenMode(u32 mode);
void Pad_SetupVibration(s32 port);
void Pad_SetVibration(s32 ch, s32 mode, s32 val);

void GsDefDispBuff2(u16 a, u16 b, u16 c, u16 d);
void GsInitGraph2(u16 w, u16 h, u16 n, s32 a, s32 b);
void GsSetFlatLight(s32 i, u8 *p);
void GsSetOrign(s32 a, s32 b);
s32 PadGetState(s32 port);
s32 PadInfoMode(s32 arg0, s32 arg1, s32 arg2);
void PadSetAct(s32 port, u8 *buf, s32 n);
s32 PadSetActAlign(s32 port, u8 *buf);
void PutDispEnv(DISPENV *env);

/* US 0x80015388 */
void Pad_Update(u8 *pad0, u8 *pad1) {
    u32 old2;
    u32 held;
    u32 old;
    u16 x;

    if (pad1[0] == 0) {
        old2 = gPad2Held;
        held = ~((pad1[2] << 8) | pad1[3]) & 0xFFFF;
        gPad2Held = held;
        gPad2Pressed = (held ^ old2) & held;
    } else {
        gPad2Held = 0;
        gPad2Pressed = 0;
    }
    if (pad0[0] == 0) {
        old = gPadHeld;
        gPadHeld = ~((pad0[2] << 8) | pad0[3]) & 0xFFFF;
        gPadHeld |= gPad2Held << 16;
        gPadPressed = (gPadHeld ^ old) & gPadHeld;
    } else {
        old = gPadHeld;
        gPadHeld = 0;
        gPadHeld |= gPad2Held << 16;
        gPadPressed = (gPadHeld ^ old) & gPadHeld;
    }
    gPadRepeat = 0;
    gPad2Repeat = 0;
    x = gPadPressed;
    if (x != 0) {
        gPadRepeat = x;
        D_8008AA08 = 20;
    }
    x = gPadHeld;
    if (x != 0) {
        if (--D_8008AA08 == 0) {
            gPadRepeat = x;
            D_8008AA08 = 4;
        }
    }
    x = gPad2Pressed;
    if (x != 0) {
        gPad2Repeat = x;
        D_8008AA0C = 20;
    }
    x = gPad2Held;
    if (x != 0) {
        if (--D_8008AA0C == 0) {
            gPad2Repeat = x;
            D_8008AA0C = 4;
        }
    }
    gPadRepeat |= gPad2Repeat << 16;
}

/* US 0x80015758 */
void Pad_SetupVibration(s32 port) {
    PadVibration *p;
    s32 r;

    p = &D_8008AA58[port >> 4].e[port & 3];
    r = PadGetState(port);
    if (r == 1) {
        p->b[3] = 0;
    }
    if (p->b[3] == 0) {
        PadSetAct(port, &p->b[1], 2);
        if (r == 2 || (r == 6 && PadSetActAlign(port, D_80051908) != 0)) {
            p->b[3] = 1;
        }
    }
}

/* US 0x80015810 */
void Pad_SetVibration(s32 ch, s32 mode, s32 val) {
    if (PadInfoMode(ch * 16, 2, 0) != 0) {
        if (mode == 0) {
            D_8008AA58[ch].e[0].b[1] = val;
        }
        if (mode == 1) {
            D_8008AA58[ch].e[0].b[2] = val;
        }
    } else if (mode == 0) {
        D_8008AA58[ch].e[0].b[1] = 0x40;
        D_8008AA58[ch].e[0].b[2] = val;
    }
}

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

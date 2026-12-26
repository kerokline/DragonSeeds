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
        gPadRepeatTimer = 20;
    }
    x = gPadHeld;
    if (x != 0) {
        if (--gPadRepeatTimer == 0) {
            gPadRepeat = x;
            gPadRepeatTimer = 4;
        }
    }
    x = gPad2Pressed;
    if (x != 0) {
        gPad2Repeat = x;
        gPad2RepeatTimer = 20;
    }
    x = gPad2Held;
    if (x != 0) {
        if (--gPad2RepeatTimer == 0) {
            gPad2Repeat = x;
            gPad2RepeatTimer = 4;
        }
    }
    gPadRepeat |= gPad2Repeat << 16;
}

/* US 0x80015758 */
void Pad_SetupVibration(s32 port) {
    PadVibration *p;
    s32 r;

    p = &gPadVibration[port >> 4].e[port & 3];
    r = PadGetState(port);
    if (r == 1) {
        p->b[3] = 0;
    }
    if (p->b[3] == 0) {
        PadSetAct(port, &p->b[1], 2);
        if (r == 2 || (r == 6 && PadSetActAlign(port, gPadActAlign) != 0)) {
            p->b[3] = 1;
        }
    }
}

/* US 0x80015810 */
void Pad_SetVibration(s32 ch, s32 mode, s32 val) {
    if (PadInfoMode(ch * 16, 2, 0) != 0) {
        if (mode == 0) {
            gPadVibration[ch].e[0].b[1] = val;
        }
        if (mode == 1) {
            gPadVibration[ch].e[0].b[2] = val;
        }
    } else if (mode == 0) {
        gPadVibration[ch].e[0].b[1] = 0x40;
        gPadVibration[ch].e[0].b[2] = val;
    }
}

/* US 0x80015520: set the screen size for a mode from the table at
 * gScreenSizes, then set up the display. The height is read after the first
 * store of the width: that order gives the retail schedule. */
void Gfx_SetScreenMode(u32 mode) {
    s32 w;
    s32 h;

    if (gScreenModePending == 0 && gDispEnvOnly == 0) {
        return;
    }
    if (mode < 10) {
        w = gScreenSizes[mode].w;
        gDrawWidths[0] = w;
        h = gScreenSizes[mode].h;
        gDrawWidths[1] = w;
        gDispWidths[0] = w;
        gDispWidths[1] = w;
        gScreenCenterX = w / 2;
        gDrawHeights[0] = h;
        gDrawHeights[1] = h;
        gDispHeights[0] = h;
        gDispHeights[1] = h;
        gDispY[1] = h;
        gScreenCenterY = h / 2;
    }
    if (gDispEnvOnly == 0) {
        gDisplayInterlaced = gDispHeights[0] / 480;
        GsInitGraph2(gDispWidths[0], gDispHeights[0], gDisplayInterlaced + 4, 0, 0);
        if (gDisplayInterlaced == 0) {
            GsDefDispBuff2(gDispX[1], gDispY[1], gDispX[0], gDispY[0]);
        } else {
            GsDefDispBuff2(gDispX[0], gDispY[0], gDispX[0], gDispY[0]);
        }
        GsSetFlatLight(0, (u8 *)gLights);
        GsSetFlatLight(1, (u8 *)gLights + 0x10);
        GsSetFlatLight(2, (u8 *)gLights + 0x20);
        GsSetOrign(gScreenCenterX, gScreenCenterY);
    } else {
        GsDRAWENV.isbg = 1;
        GsDRAWENV.ofs[1] = 0;
        GsDRAWENV.ofs[0] = 0;
        GsDISPENV.disp.x = gDispX[0];
        GsDISPENV.disp.y = gDispY[0];
        GsDISPENV.disp.w = gDispWidths[0];
        GsDISPENV.disp.h = gDispHeights[0];
        PutDispEnv(&GsDISPENV);
    }
    gScreenModePending = 0;
}

#include "common.h"

extern u32 gPadHeld;
extern u32 gPad2Held;
extern u32 gPadPressed;
extern u32 gPad2Pressed;
extern u32 gPadRepeat;
extern u32 gPad2Repeat;
extern s32 D_8008AA08;
extern s32 D_8008AA0C;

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

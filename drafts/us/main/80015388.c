// 23 differences (cmp.py -m), first: +0x5C pad0 arms: retail keeps one %hi(gPadHeld) in a0 across both arms and the join (lui a0 in the bnez slot), ours makes one per arm; old/v in a3/a1 (retail a1/v1). pad1 block matches: o read first, ~((p[2] << 8) | p[3]).
#include "common.h"

extern u32 gPadHeld;
extern u32 gPad2Held;
extern u32 D_8008A938;
extern u32 gPad2Pressed;
extern u32 D_8008A940;
extern u32 gPad2Repeat;
extern s32 D_8008AA08;
extern s32 D_8008AA0C;

void Pad_Update(u8 *pad0, u8 *pad1) {
    u32 v;
    u32 old;
    u32 *p;
    u32 *q;
    u32 w;
    u32 o;
    u16 x;
    u32 t;

    if (pad1[0] == 0) {
        o = gPad2Held;
        w = ~((pad1[2] << 8) | pad1[3]) & 0xFFFF;
        gPad2Held = w;
        gPad2Pressed = (w ^ o) & w;
    } else {
        gPad2Held = 0;
        gPad2Pressed = 0;
    }
    if (pad0[0] == 0) {
        old = gPadHeld;
        t = ~((pad0[2] << 8) | pad0[3]) & 0xFFFF;
        gPadHeld = t;
        v = t | (gPad2Held << 16);
    } else {
        old = gPadHeld;
        gPadHeld = 0;
        v = gPad2Held << 16;
    }
    gPadHeld = v;
    D_8008A938 = (v ^ old) & v;
    D_8008A940 = 0;
    gPad2Repeat = 0;
    x = D_8008A938;
    if (x != 0) {
        D_8008A940 = x;
        D_8008AA08 = 20;
    }
    x = gPadHeld;
    if (x != 0) {
        if (--D_8008AA08 == 0) {
            D_8008A940 = x;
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
    D_8008A940 |= gPad2Repeat << 16;
}

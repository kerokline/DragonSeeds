#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s32 state;
    s32 cursor;
    s32 confirm;
    s32 padIndex;
} PadPauseState;

typedef struct {
    s16 x, y, w, h, u, v;
} PanelRect;

void func_80014C84(s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);
void func_80035610(GsSPRITE *sprite, void *ot, s32 arg2);

extern s32 gPadCheckMode;
extern u8 D_800884C0;
extern s32 D_8008A954;
extern s32 D_8005AC50[2];
extern u8 D_8005AC58[][20];
extern s32 D_8008433C;
extern s32 D_80084338[2];
extern u32 D_80086430;
extern u32 D_80086434;
extern u32 gPadHeld;
extern u32 gPad2Held;
extern u32 gPadPressed;
extern u32 gPad2Pressed;
extern u32 gPadRepeat;
extern u32 gPad2Repeat;
extern s32 gSoftReset;
extern s32 D_8005AC48;
extern s16 D_800972FC;
extern GsSPRITE D_8008A800;
extern PadPauseState D_8008A738;
extern PanelRect D_80051890[];
extern PanelRect D_800518C0[];

/* US 0x80013B54 */
s32 Pad_DisconnectPause(void) {
    s32 bad[2];
    s32 ret;
    s32 anyBad;
    s32 count;
    s32 x0;
    s32 y0;
    u32 pressed;
    u32 p1;
    s32 i;
    s32 j;
    s32 t;
    s32 low;

    ret = 0;
    bad[0] = 0;
    bad[1] = 0;
    anyBad = 0;
    if (gPadCheckMode == 0) {
        goto done;
    }
    if (D_800884C0 != 0) {
        goto done;
    }
    D_8008A954++;
    if (D_8005AC50[0] != 2 && D_8005AC50[0] != 4 && D_8005AC50[0] != 5 &&
        D_8005AC50[0] != 7) {
        bad[0] = 1;
    }
    if (gPadCheckMode == 1 || gPadCheckMode == 5 || gPadCheckMode == 6) {
        x0 = 0x60;
        y0 = 0x50;
        count = 1;
    } else {
        x0 = 0x18;
        y0 = 0x50;
        count = 2;
        if (D_8005AC50[1] != 2 && D_8005AC50[1] != 4 && D_8005AC50[1] != 5 &&
            D_8005AC50[1] != 7) {
            bad[1] = 1;
        }

    }
    if (bad[0] == 1 || bad[1] == 1) {
        anyBad = 1;
    }
    if (bad[1] == 0 && D_8008433C != 0) {
        if (bad[0] == 0) {
            D_8008A738.padIndex = 1;
        }
    }
    if (bad[0] == 0 && D_80084338[0] != 0 && bad[1] == 0) {
        D_8008A738.padIndex = 0;
    }

    pressed = (gPad2Held ^ D_80086434) & gPad2Held;
    D_8008A738.padIndex &= 1;
    D_80086434 = gPad2Held;
    p1 = (gPadHeld ^ D_80086430) & gPadHeld;
    D_80086430 = gPadHeld;
    if (D_8008A738.padIndex == 0) {
        pressed = p1;
    }
    D_80084338[0] = bad[0];
    D_80084338[1] = bad[1];

    switch (D_8008A738.state) {
    case 0:
        D_8008A738.cursor = 0;
        D_8008A738.confirm = 1;
        D_8008A738.state++;
    case 1:
        if (anyBad != 0) {
            D_8008A738.state++;
        }
        break;
    case 2:
        D_8008A738.state++;
    case 3:
        ret = 1;
        if (anyBad == 0) {
            D_8008A738.state++;
        }
        break;
    case 4:
        D_8008A738.cursor = 0;
        D_8008A738.confirm = 1;
        D_8008A738.state++;
    case 5:
        ret = 1;
        if (anyBad != 0) {
            D_8008A738.state = 2;
        } else if (pressed & 0x5000) {
            D_8008A738.cursor = (D_8008A738.cursor + 1) & 1;
        } else if (pressed & 0x840) {
            if (D_8008A738.cursor == 0) {
                D_8008A738.state = 100;
            } else {
                D_8008A738.state++;
            }
        }
        break;
    case 6:
        D_8008A738.cursor = 0;
        D_8008A738.confirm = 1;
        D_8008A738.state++;
    case 7:
        ret = 1;
        if (anyBad != 0) {
            D_8008A738.state = 2;
        } else if (pressed & 0xA000) {
            D_8008A738.confirm = (D_8008A738.confirm + 1) & 1;
        } else if (pressed & 0x40) {
            if (D_8008A738.confirm == 0) {
                gSoftReset = ret;
                D_8005AC48 = 0;
                D_8008A738.state = 100;
            } else {
                D_8008A738.state = 4;
            }
        }
        break;
    default:
        gPad2Pressed = 0;
        gPadPressed = 0;
        gPad2Repeat = 0;
        gPadRepeat = 0;
        D_8008A738.state = 0;
        break;
    }

    if (ret != 0) {
        gPad2Held = 0;
        gPadHeld = 0;
        gPad2Pressed = 0;
        gPadPressed = 0;
        gPad2Repeat = 0;
        gPadRepeat = 0;
    }

    switch (D_8008A738.state) {
    case 2:
    case 3:
        for (i = 0; i < count; i++) {
            if (bad[i] == 1) {
                func_80014C84(0, 0x380, 0x1A0, 0x40000000,
                              x0 + i * 0x90 + 0x48, y0 + 0x30, 0x10, 0xC,
                              i * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
                func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
                func_80014C84(0, 0x380, 0x1A0, 0x40000000, x0 + i * 0x90,
                              y0, 0x80, 0x40, 0, 0xA0, 0x390, 0x1EA);
                func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
            }
        }
        break;
    case 4:
    case 5:
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x70, 0x54, 0x10, 0xC,
                      D_8008A738.padIndex * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x80, 0x54, 0x10, 0xC,
                      0xF0, 0xCC, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x90, 0x54, 0x30, 0xC,
                      0x80, 0xB4, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x60, 0x50, 0x80, 0x14,
                      0x80, 0xA0, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                func_80014C84(0, 0x380, 0x1A0, 0x40000000,
                              D_80051890[i * 2 + j].x, D_80051890[i * 2 + j].y,
                              D_80051890[i * 2 + j].w, D_80051890[i * 2 + j].h,
                              D_80051890[i * 2 + j].u, D_80051890[i * 2 + j].v,
                              0x390, 0x1EA);
                if (i == D_8008A738.cursor) {
                    s32 d;
                    t = D_8008A954 << 3;
                    low = t & 0xFF;
                    if (t & 0x80) {
                        d = 0x11F - low;
                    } else {
                        d = low + 0x20;
                    }
                    D_8008A800.b = d;
                    D_8008A800.g = d;
                    D_8008A800.r = d;
                } else {
                    D_8008A800.b = 0x40;
                    D_8008A800.g = 0x40;
                    D_8008A800.r = 0x40;
                }
                func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
            }
        }
        break;
    case 6:
    case 7:
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x70, 0x54, 0x10, 0xC,
                      D_8008A738.padIndex * 16 + 0xD0, 0xCC, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x80, 0x54, 0x10, 0xC,
                      0xF0, 0xCC, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x90, 0x54, 0x30, 0xC,
                      0x80, 0xB4, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x78, 0x68, 0x50, 0xC, 0x80,
                      0xCC, 0x390, 0x1EA);
        func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
        for (i = 0, y0 = 0x50; i < 2; i++) {
            func_80014C84(0, 0x380, 0x1A0, 0x40000000, 0x60, y0, 0x80, 0x14,
                          0x80, 0xA0, 0x390, 0x1EA);
            func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
            y0 += 0x14;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                func_80014C84(0, 0x380, 0x1A0, 0x40000000,
                              D_800518C0[i * 3 + j].x, D_800518C0[i * 3 + j].y,
                              D_800518C0[i * 3 + j].w, D_800518C0[i * 3 + j].h,
                              D_800518C0[i * 3 + j].u, D_800518C0[i * 3 + j].v,
                              0x390, 0x1EA);
                if (i == D_8008A738.confirm) {
                    s32 d;
                    t = D_8008A954 << 3;
                    low = t & 0xFF;
                    if (t & 0x80) {
                        d = 0x11F - low;
                    } else {
                        d = low + 0x20;
                    }
                    D_8008A800.b = d;
                    D_8008A800.g = d;
                    D_8008A800.r = d;
                } else {
                    D_8008A800.b = 0x40;
                    D_8008A800.g = 0x40;
                    D_8008A800.r = 0x40;
                }
                func_80035610(&D_8008A800, D_8005AC58[D_800972FC], 0);
            }
        }
        break;
    }
done:
    return ret;
}

#include "common.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    s16 w;
    s16 h;
} ScreenSize;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 padC[0xC];
    u8 unk18;
} Unk97278;

void func_80036140(u16 w, u16 h, u16 n, s32 a, s32 b);
void func_80037EC0(u16 a, u16 b, u16 c, u16 d);
void func_80037320(s32 i, u8 *p);
void func_80036770(s32 a, s32 b);
void func_8004749C(RECT *r);
extern s32 D_800884A8;
extern s32 D_80086488;
extern ScreenSize D_80051910[];
extern s32 D_8008A828[2];
extern s32 D_8008A830[2];
extern s32 D_8008A838[2];
extern s32 D_8008A840[2];
extern s32 D_8008A994;
extern s32 D_80086438;
extern s32 D_8008643C;
extern s32 D_8005AC38;
extern s32 D_8008A980[2];
extern s32 D_8008A990[2];
extern u8 D_8008A9D8[];
extern RECT D_800972D8;
extern Unk97278 D_80097278;

/* US 0x80015520: set the screen size for a mode from the table at
 * D_80051910, then set up the display. The height is read after the first
 * store of the width: that order gives the retail schedule. */
void Gfx_SetScreenMode(u32 mode) {
    s32 w;
    s32 h;

    if (D_800884A8 == 0 && D_80086488 == 0) {
        return;
    }
    if (mode < 10) {
        w = D_80051910[mode].w;
        D_8008A828[0] = w;
        h = D_80051910[mode].h;
        D_8008A828[1] = w;
        D_8008A838[0] = w;
        D_8008A838[1] = w;
        D_80086438 = w / 2;
        D_8008A830[0] = h;
        D_8008A830[1] = h;
        D_8008A840[0] = h;
        D_8008A840[1] = h;
        D_8008A994 = h;
        D_8008643C = h / 2;
    }
    if (D_80086488 == 0) {
        D_8005AC38 = D_8008A840[0] / 480;
        func_80036140(D_8008A838[0], D_8008A840[0], D_8005AC38 + 4, 0, 0);
        if (D_8005AC38 == 0) {
            func_80037EC0(D_8008A980[1], D_8008A990[1], D_8008A980[0], D_8008A990[0]);
        } else {
            func_80037EC0(D_8008A980[0], D_8008A990[0], D_8008A980[0], D_8008A990[0]);
        }
        func_80037320(0, D_8008A9D8);
        func_80037320(1, D_8008A9D8 + 0x10);
        func_80037320(2, D_8008A9D8 + 0x20);
        func_80036770(D_80086438, D_8008643C);
    } else {
        D_80097278.unk18 = 1;
        D_80097278.unkA = 0;
        D_80097278.unk8 = 0;
        D_800972D8.x = D_8008A980[0];
        D_800972D8.y = D_8008A990[0];
        D_800972D8.w = D_8008A838[0];
        D_800972D8.h = D_8008A840[0];
        func_8004749C(&D_800972D8);
    }
    D_800884A8 = 0;
}

#include "common.h"

typedef struct {
    s32 x, y;
    s32 w, h;
} Rect32;

typedef struct {
    s32 unk0;
    s32 unk4;
} S3858;

void func_80018BBC(s32);
void func_800187F4(s32);
void func_800168F4(char *, s32);
void func_80016AE0(s32 src, s32 dst, s32 arg2);
void func_8001B3FC(void);
void func_8001B710(void);
void func_8001AC08(s32, s32, s32, s32, s32);
void func_8001AD7C(s32, s32, s32, s32, s32);
void func_80046C6C(s32);
void func_80045EB0(s32, s32);
s32 func_80045F50(s32, s32, s32, s32, s32, s32);
void func_80045E70(s32);
extern s32 D_800884D8;
extern s32 gDmModeState;
extern s32 D_80086438;
extern s32 D_8008643C;
extern S3858 D_80093858;
extern char D_8009D854[];
extern Rect32 D_800AFCCC[];

/* US 0x8009DD84 (JOB/DM.X) */
void func_8009DD84(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (D_800884D8 == 0) {
        D_800884D8 = 1;
        gDmModeState = 0x1000D;
        return;
    }
    func_80018BBC(4);
    func_800187F4(6);
    func_800168F4(D_8009D854, 0x80160000);
    i = 0;
    base = (u8 *)0x80160000;
    for (; i < 3; i++) {
        src = ((s32 *)(base + 4))[i];
        src += (s32)base;
        dst = 0x80120000;
        dst += i * 0x8100;
        func_80016AE0(src, dst, 0);
    }
    func_8001B3FC();
    func_8001B710();
    i = 3;
    base = (u8 *)0x80160000;
    for (; i < 7; i++) {
        func_80016AE0(((s32 *)(base + 4))[i] + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, D_800AFCCC[i].x, D_800AFCCC[i].y, D_800AFCCC[i].w, D_800AFCCC[i].h);
        func_80046C6C(0);
    }
    func_8001AD7C(0x13, 0x340, 0xC0, 0x3B0, 0x1EF);
    func_80045EB0(0x380, 0x100);
    func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
    if (D_80093858.unk4 != 0) {
        D_80093858.unk0 = 0;
        D_80093858.unk4 = 0;
        gDmModeState = 0x10007;
    } else {
        gDmModeState = 0x10002;
    }
}

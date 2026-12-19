#include "common.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

void func_80045EB0(s32, s32);
s32 func_80045F50(s32, s32, s32, s32, s32, s32);
void func_80045E70(s32);
void func_800168F4(char *, s32);
void func_80016AE0(s32 src, s32 dst, s32 arg2);
void func_8001B3FC(void);
void func_8001B710(void);
void func_8001AC08(s32, s32, s32, s32, s32);
void func_80046C6C(s32);
extern s32 D_80086438;
extern s32 D_8008643C;
extern char D_8009DC94[];
extern char D_8009DCA0[];
extern RECT D_800AFD3C[];

/* US 0x800A55F8 (JOB/DM.X) */
void func_800A55F8(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    func_80045EB0(0x380, 0x100);
    func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
    i = 0;
    base = (u8 *)0x80160000;
    func_800168F4(D_8009DC94, (s32)base);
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
    for (; i < 10; i++) {
        func_80016AE0(((s32 *)(base + 4))[i] + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, D_800AFD3C[i].x, D_800AFD3C[i].y, D_800AFD3C[i].w, D_800AFD3C[i].h);
        func_80046C6C(0);
    }
    func_800168F4(D_8009DCA0, 0x80160000);
}

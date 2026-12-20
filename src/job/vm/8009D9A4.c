#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

void func_800168F4(void *arg0, void *arg1);
void func_80016AE0(void *src, void *dst, s32 arg2);
void func_800187F4(s32 arg0);
void func_800189FC(s32 arg0, s32 arg1);
void func_80018BBC(s32 arg0);
void func_8001A7B8(s32 arg0);
void func_8001AC08(void *arg0, s32 x, s32 y, s32 w, s32 h);
void func_8001B3FC(void);
void func_8001B710(void);
void func_80045E70(s32 arg0);
void func_80045EB0(s32 arg0, s32 arg1);
s32 func_80045F50(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b);
void func_80046C6C(s32 arg0);

extern s32 D_80086438;
extern s32 D_8008643C;
extern s32 D_8008A784;
extern u8 D_8009D718[];
extern s16 D_8008A786;
extern s32 gBattleCtx;
extern Rect16 D_800AA7E8[];

/* US 0x8009D9A4 (JOB/VM.X) */
void func_8009D9A4(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (D_8008A786 != 0) {
        func_80018BBC(7);
        func_800189FC(1, 2);
        func_800187F4(0xB);
        func_800168F4(D_8009D718, (void *)0x80160000);
        i = 0;
        base = (u8 *)0x80160000;
        for (; i < 3; i++) {
            src = ((s32 *)(base + 4))[i];
            src += (s32)base;
            dst = 0x80120000;
            dst += i * 0x8100;
            func_80016AE0((void *)src, (void *)dst, 0);
        }
        func_8001B3FC();
        func_8001B710();
        i = 3;
        base = (u8 *)0x80160000;
        for (; i < 7; i++) {
            func_80016AE0((void *)(((s32 *)(base + 4))[i] + (s32)base), (void *)0x80120000, 0);
            func_8001AC08((void *)0x80120000, D_800AA7E8[i].x, D_800AA7E8[i].y, D_800AA7E8[i].w, D_800AA7E8[i].h);
            func_80046C6C(0);
        }
        func_80045EB0(0x380, 0x100);
        func_80045E70(func_80045F50(0x10 - D_80086438, 0x10 - D_8008643C, 0x100, 0xC8, 0, 0x200));
        D_8008A786 = 0;
    }
    func_8001A7B8(0);
    D_8008A784 = gBattleCtx;
}

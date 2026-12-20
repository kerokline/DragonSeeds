#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[6];
    s16 vab;
} SoundState;

s32 func_8004A140(char *fmt, ...);
void func_80018BBC(s32 arg);
void func_800168F4(s32 file, u8 *dst);
void func_80016AE0(u8 *src, u8 *dst, s32 arg2);
s16 func_8002B180(u8 *head, s32 id);
s16 func_8002B940(u8 *body);
void func_8002BAF0(s32 arg);
s16 func_80020FC0(u8 *seq, s16 vab);
void func_80025480(s16 seq, s32 l, s32 r);
extern char D_80010B2C[];
extern char D_80010B38[];
extern char D_80010B40[];
extern char D_80010B50[];
extern u8 D_80092168[4];
extern u8 D_8009216C[4];
extern Pair D_80092118[4];
extern s32 D_80051D34[];
extern s32 D_80160004;
extern s32 D_80160008;
extern s32 D_8016000C;
extern SoundState D_800922D8;
extern s16 D_800922EE;
extern s32 D_80092154;
extern u8 D_8008A718[];
extern s32 D_800884DC;

/* US 0x800187F4 */
void func_800187F4(s32 idx) {
    s32 n = idx;
    /* REFACTOR(count): this first value is never read. The set before
     * the third load makes base live from the top, so cse keeps base as
     * the head of its constant and does not replace it with the copy of
     * the first two loads. base then dies in a0 (move a0,s0). */
    u8 *base = (u8 *)0x80160000;
    s32 off;

    if (D_80092168[3] == 1 && D_80092118[3].a == 1 && D_80092118[3].b == idx) {
        func_8004A140(D_80010B2C);
        return;
    }
    func_8004A140(D_80010B38);
    if (D_80092168[3] == 1) {
        func_80018BBC(4);
    }
    func_800168F4(D_80051D34[n], (u8 *)0x80160000);
    /* REFACTOR(count): one variable for the three header words. It is
     * set three times, so it is not local, and it does not get the a0
     * hint of the sum (retail word in v0) */
    off = D_80160004;
    func_80016AE0((u8 *)0x80160000 + off, (u8 *)0x801F8000, 0);
    off = D_80160008;
    func_80016AE0((u8 *)0x80160000 + off, (u8 *)0x80120000, 0);
    base = (u8 *)0x80160000;
    off = D_8016000C;
    func_80016AE0((u8 *)(off + (s32)base), (u8 *)0x801FC000, 0);
    D_800922D8.vab = func_8002B180((u8 *)0x801F8000, 3);
    if (D_800922D8.vab < 0) {
        D_80092154 = 1;
        func_8004A140(D_80010B40, D_800922D8.vab);
        return;
    }
    if (func_8002B940((u8 *)0x80120000) != D_800922D8.vab) {
        D_80092154 = 2;
        func_8004A140(D_80010B50);
        return;
    }
    func_8002BAF0(1);
    D_800922EE = func_80020FC0((u8 *)0x801FC000, D_800922D8.vab);
    func_80025480(D_800922EE, D_8008A718[1], D_8008A718[1]);
    D_80092168[3] = 1;
    D_8009216C[3] = 1;
    D_80092118[3].a = 1;
    D_80092118[3].b = idx;
#ifndef VERSION_JP
    /* JP does not have this statement (logic) */
    D_800884DC &= 1;
#endif
}

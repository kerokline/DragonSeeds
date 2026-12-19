#include "common.h"

typedef struct { u8 b0, b1, b2, b3; } S4;
extern S4 D_80093860[];
extern u8 D_800EA8B4[];
extern u8 D_800E4A64[];
extern u8 D_800EA8EC[];
extern char D_8009DCB0[];
s32 func_800149F4(s32);
void func_8004A140(char *);

/* US 0x800ADDCC */
void func_800ADDCC(void) {
    s32 mask = 0;
    s32 j = 0;
    s32 k;
    s32 t1 = (s32)D_800EA8B4;
    s32 t2 = (s32)D_800E4A64;
    S4 *p = D_80093860;
    u8 *q = D_800EA8EC;
    s32 r;

top:
    p->b0 = func_800149F4(10);
    k = 0;
loop:
    /* REFACTOR(weight): raises mask above j in global allocation */
    do {
        r = (mask >> p->b0) & 1;
    } while (0);
    if (!r) {
        mask |= 1 << p->b0;
        goto done;
    }
    p->b0++;
    if (p->b0 >= 10) {
        p->b0 = 0;
    }
    k++;
    if (k < 10) goto loop;
done:
    j++;
    r = func_800149F4(q[1]) + q[0];
    p->b1 = r;
    k = *(u8 *)(p->b0 + t1);
    k *= 4;
    q += 2;
    r = *(u8 *)(k + t2);
    r = func_800149F4(r + 1);
    /* REFACTOR(weight): keeps k++ after the call in sched1 */
    do {
        k++;
    } while (0);
    p->b2 = *(u8 *)(r + k + t2);
    p->b3 = func_800149F4(2);
    p++;
    if (j < 3) goto top;
    func_8004A140(D_8009DCB0);
}

#include "common.h"

void func_80016AE0(void *data, void *dest, s32 mode);
void func_8001A098(void *buf, s32 idx, s32 n);
extern void *D_80051F04[];
extern void *D_80051F14[];

#define WORK ((void *)0x80150000)
#define AL(x) ((x) >> 2 << 2)

/* US 0x800199AC */
void func_800199AC(s32 idx, s32 a, s32 b) {
    u32 *arc;
    u32 *p;
    s32 n;
    s32 t;

    arc = (u32 *)0x80160004;
    arc += a >> 1;
    /* REFACTOR(count): t holds the archive address, and then the entry
     * count. The second set makes cse forget that p is t + 4, so the
     * first ++p stays a separate add. */
    t = AL(*arc) + 0x80160000;
    p = (u32 *)t + 1;
    arc = (u32 *)t;
    n = t = *arc;
    func_80016AE0((u8 *)arc + AL(arc[1]), D_80051F04[idx + 2], 0);
    func_80016AE0((u8 *)arc + AL(*++p), D_80051F04[idx], 0);
    for (; n >= 3; n--) {
        func_80016AE0((u8 *)arc + AL(*++p), WORK, 0);
        func_8001A098(WORK, idx, 0x13);
    }
    arc = (u32 *)0x80170004;
    arc += b >> 1;
    t = AL(*arc) + 0x80170000;
    p = (u32 *)t + 1;
    arc = (u32 *)t;
    n = t = *arc;
    func_80016AE0((u8 *)arc + AL(arc[1]), D_80051F14[idx], 0);
    for (; n >= 2; n--) {
        func_80016AE0((u8 *)arc + AL(*++p), WORK, 0);
        func_8001A098(WORK, idx, 0x13);
    }
}

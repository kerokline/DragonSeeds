// 37 differences, first: regalloc / archive base split like a symbol. Not changed in round 4.
#include "common.h"

void func_80016AE0(void *data, void *dest, s32 mode);
void func_8001A098(void *buf, s32 idx, s32 n);
extern void *D_80051F04[];
extern void *D_80051F14[];

#define WORK ((void *)0x80150000)
#define AL(x) ((x) >> 2 << 2)

/* US 0x800199AC */
void func_800199AC(s32 idx, s32 a, s32 b) {
    u8 *arc;
    u32 *p;
    s32 n;

    p = &((u32 *)0x80160004)[a >> 1];
    arc = (u8 *)0x80160000 + AL(*p);
    p = (u32 *)arc + 1;
    n = *(u32 *)arc;
    func_80016AE0(arc + AL(*p++), D_80051F04[idx + 2], 0);
    func_80016AE0(arc + AL(*p++), D_80051F04[idx], 0);
    for (; n >= 3; n--) {
        func_80016AE0(arc + AL(*p++), WORK, 0);
        func_8001A098(WORK, idx, 0x13);
    }
    p = &((u32 *)0x80170004)[b >> 1];
    arc = (u8 *)0x80170000 + AL(*p);
    p = (u32 *)arc + 1;
    n = *(u32 *)arc;
    func_80016AE0(arc + AL(*p++), D_80051F14[idx], 0);
    for (; n >= 2; n--) {
        func_80016AE0(arc + AL(*p++), WORK, 0);
        func_8001A098(WORK, idx, 0x13);
    }
}

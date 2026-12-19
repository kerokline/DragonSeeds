#include "common.h"

void func_80051090(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6);
void func_800517A0(u8 *data);
void func_80051688(s16 x, s16 y, s16 z);

/* US 0x800514A4 */
void func_800514A4(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, u16 a6, u8 *data) {
    func_80051090(a0, a1, a2, a3, a4, a5, a6);
    func_800517A0(data);
    func_80051688(a0, a1, a2);
}

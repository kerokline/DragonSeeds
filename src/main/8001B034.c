#include "common.h"

void func_800168F4(u8 *name, u8 *dest);
extern u8 D_800116B4[];
extern u8 D_800116C0[];

/* US 0x8001B034 */
void func_8001B034(void) {
    func_800168F4(D_800116B4, (u8 *)0x80160000);
    func_800168F4(D_800116C0, (u8 *)0x80170000);
}

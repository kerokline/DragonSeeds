#include "common.h"

void func_80015810(s32 arg0, s32 arg1, s32 arg2);

/* US 0x800C46F4 */
void func_800C46F4(void) {
    func_80015810(0, 0, 0);
    func_80015810(0, 1, 0);
    func_80015810(1, 0, 0);
    func_80015810(1, 1, 0);
}

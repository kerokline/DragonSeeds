#include "common.h"

void func_8004C9AC(s32 arg0, void *arg1, void *arg2);
extern u8 D_80093700[];
extern u8 D_800937BC[];

/* US 0x8001A624 */
void func_8001A624(void) {
    func_8004C9AC(1, D_80093700, D_800937BC);
}

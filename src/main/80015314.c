#include "common.h"

s32 func_80016A98(s32 arg0);
void func_800168F4(u8 *arg0, s32 arg1);
extern u8 D_80010118[];
extern s32 D_80010140;
extern s32 D_8008A748;

/* US 0x80015314 */
s32 func_80015314(void) {
    s32 ok = 0;

    if (D_8008A748 != 0) {
        if (func_80016A98(1) != 0) {
            return ok;
        }
        func_800168F4(D_80010118, D_80010140);
        D_8008A748 = 0;
    }
    if (func_80016A98(1) == 0) {
        ok = 1;
    }
    return ok;
}

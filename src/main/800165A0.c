#include "common.h"

s32 open(s32 arg0, s32 arg1);
void close(s32 arg0);
extern s32 D_8005193C;
extern s32 D_80051938;

/* US 0x800165A0 */
s32 Host_IsPresent(void) {
    s32 fd;
    s32 ok;

    if (D_8005193C == -1) {
        fd = open(D_80051938, 1);
        if (fd >= 0) {
            close(fd);
            ok = 1;
        } else {
            ok = 0;
        }
        D_8005193C = ok;
    }
    return D_8005193C;
}

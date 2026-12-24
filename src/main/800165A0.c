#include "common.h"
#include "exe.h"

s32 open(u8 *name, s32 mode);
void close(s32 arg0);

/* US 0x800165A0 */
s32 Host_IsPresent(void) {
    s32 fd;
    s32 ok;

    if (gHostPresent == -1) {
        fd = open(D_80051938, 1);
        if (fd >= 0) {
            close(fd);
            ok = 1;
        } else {
            ok = 0;
        }
        gHostPresent = ok;
    }
    return gHostPresent;
}

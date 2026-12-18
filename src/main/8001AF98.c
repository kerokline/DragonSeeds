#include "common.h"

void func_8004A140(u8 *arg0);
extern u8 D_80010BB4[];

/* US 0x8001AF98 */
void func_8001AF98(u8 *buf, s32 size) {
    s32 i;

    func_8004A140(D_80010BB4);
    for (i = 0; i < size; i++) {
        *buf++ = 0;
    }
}

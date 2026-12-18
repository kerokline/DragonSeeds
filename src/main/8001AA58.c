#include "common.h"

void func_8002AD70(void);
void func_8002AD60(void);
extern u8 D_8008A71B;

/* US 0x8001AA58 */
void func_8001AA58(void) {
    if (D_8008A71B == 0) {
        func_8002AD70();
    } else {
        func_8002AD60();
    }
}

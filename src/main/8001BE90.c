#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair D_8008A780;
extern SPair D_8008A94C;
extern void (*D_8005236C[])(void);
extern void (*D_80093840)(void);

/* US 0x8001BE90 */
void func_8001BE90(void) {
    if (D_8008A780.unk2 != 0) {
        *(s32 *)&D_8008A94C = 0x10000;
        D_8008A780.unk2 = 0;
    }
    D_80093840 = D_8005236C[D_8008A94C.unk0];
    D_80093840();
}

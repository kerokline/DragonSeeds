#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair D_8008A780;
extern SPair D_8008A960;
extern void (*D_8005232C[])(void);
extern void (*D_80093848)(void);

/* US 0x8001BDC8 */
void func_8001BDC8(void) {
    if (D_8008A780.unk2 != 0) {
        *(s32 *)&D_8008A960 = 0x10000;
        D_8008A780.unk2 = 0;
    }
    D_80093848 = D_8005232C[D_8008A960.unk0];
    D_80093848();
}

#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 func_80015314(void);
extern SPair D_8008A94C;
extern s32 D_8008A748;

/* US 0x8001BCE0 */
void func_8001BCE0(void) {
    if (D_8008A94C.unk2 != 0) {
        D_8008A748 = 1;
        D_8008A94C.unk2 = 0;
    }
    if (func_80015314() != 0) {
        *(s32 *)&D_8008A94C = 0x10004;
    }
}

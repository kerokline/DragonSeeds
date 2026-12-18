#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 func_80015314(void);
extern SPair D_8008A960;
extern s32 D_8008A748;

/* US 0x8001BA18 */
void func_8001BA18(void) {
    if (D_8008A960.unk2 != 0) {
        D_8008A748 = 1;
        D_8008A960.unk2 = 0;
    }
    if (func_80015314() != 0) {
        *(s32 *)&D_8008A960 = 0x10003;
    }
}

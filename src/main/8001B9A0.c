#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void func_800139F8(void);
extern SPair D_8008A950;
extern s16 D_80084344;
extern s32 D_80093858;
extern u8 D_800884C0;

/* US 0x8001B9A0 */
void func_8001B9A0(void) {
    if (D_8008A950.unk2 != 0) {
        D_8008A950.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        D_80093858 = 1;
        *(s32 *)&D_8008A950 = 0x10000;
        func_800139F8();
        D_800884C0 = 1;
    }
}

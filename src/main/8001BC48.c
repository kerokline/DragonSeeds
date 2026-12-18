#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void func_800139F8(void);
extern s16 D_80084344;
extern u8 D_800884C0;
extern SPair D_8008A988;

/* US 0x8001BC48 */
void func_8001BC48(void) {
    if (D_8008A988.unk2 != 0) {
        D_8008A988.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        func_800139F8();
        D_800884C0 = 1;
        *(s32 *)&D_8008A988 = 0x10001;
    }
}

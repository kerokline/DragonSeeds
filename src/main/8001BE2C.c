#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair D_8008A780;
extern SPair D_8008A988;
extern void (*D_80052358[])(void);
extern void (*D_80093850)(void);

/* US 0x8001BE2C */
void func_8001BE2C(void) {
    if (D_8008A780.unk2 != 0) {
        *(s32 *)&D_8008A988 = 0x10000;
        D_8008A780.unk2 = 0;
    }
    D_80093850 = D_80052358[D_8008A988.unk0];
    D_80093850();
}

#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair D_8008A780;
extern SPair D_8008A970;
extern void (*D_80052380[])(void);
extern void (*D_8009384C)(void);

/* US 0x8001BEF4 */
void func_8001BEF4(void) {
    if (D_8008A780.unk2 != 0) {
        *(s32 *)&D_8008A970 = 0x10000;
        D_8008A780.unk2 = 0;
    }
    D_8009384C = D_80052380[D_8008A970.unk0];
    D_8009384C();
}

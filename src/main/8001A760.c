#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

void func_80025360(s32 arg0, s32 arg1);
extern Pair D_80051954[];

/* US 0x8001A760 */
void func_8001A760(s32 arg0) {
    func_80025360(D_80051954[arg0].a, D_80051954[arg0].b);
}

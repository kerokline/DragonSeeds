#include "common.h"
typedef struct { s32 a; s32 b; s32 c; s32 pad[7]; } S40;
extern S40 D_800AB238[];
/* US 0x800A8634 (JOB/VM.X) */
void func_800A8634(s32 i) {
    D_800AB238[i].c = 0;
    D_800AB238[i].a = 0;
}

#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

extern Struct_800EDBB8 D_800EDBB8[];
extern s32 D_800C7960[];

/* US 0x800C4680 */
void func_800C4680(s32 arg0, s32 arg1) {
    s32 *e;
    D_800EDBB8[arg0].unk0 = arg1;
    D_800EDBB8[arg0].unk4 = 0;
    e = (s32 *)(D_800C7960[arg0] + D_800EDBB8[arg0].unk0 * 8);
    /* REFACTOR(count): *e++ is one more reference for e. It decides the v0/v1 tie in local allocation. */
    D_800EDBB8[arg0].unkC = *e++;
    D_800EDBB8[arg0].unk8 = *e;
    D_800EDBB8[arg0].unk10 = *(s16 *)(*(s32 *)(D_800C7960[arg0] + 0x60) + D_800C7960[arg0] + 2);
}

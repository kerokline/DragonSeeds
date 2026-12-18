#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Slot;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    Pair e[1];
} PairTable;

extern Slot D_80093238[];
extern PairTable *D_80051EEC[];

/* US 0x8001AFEC */
void func_8001AFEC(s32 i, s32 j) {
    D_80093238[i].unk0 = j;
    D_80093238[i].unk4 = 0;
    D_80093238[i].unk8 = D_80051EEC[i]->e[j].unk4;
}

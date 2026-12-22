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

extern Slot gModelAnims[];
extern PairTable *D_80051EEC[];

/* US 0x8001AFEC */
void Model_SetAnim(s32 i, s32 j) {
    gModelAnims[i].unk0 = j;
    gModelAnims[i].unk4 = 0;
    gModelAnims[i].unk8 = D_80051EEC[i]->e[j].unk4;
}

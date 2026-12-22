#include "common.h"

typedef struct {
    u8 unk0[0x18];
    s32 size;
    u8 unk1C[0xC];
} Entry28;

/* US 0x8001A654: the number of 0x2000-byte blocks that count entries use. */
s32 Card_CountBlocks(s32 count, Entry28 *p) {
    s32 i;
    s32 n;

    n = 0;
    for (i = 0; i < count; i++) {
        n += p[i].size / 0x2000 + ((p[i].size & 0x1FFF) != 0);
    }
    return n;
}

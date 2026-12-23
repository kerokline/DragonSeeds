#include "common.h"
#include "exe.h"

void Lzss_Decode(void *data, void *dest, u8 *stop);
void Tex_Load(void *buf, s32 idx, s32 n);

#define WORK (PS1_ADDR(0x80150000))
#define AL(x) ((x) >> 2 << 2)

/* US 0x800199AC */
void Model_UnpackGear(s32 idx, s32 a, s32 b) {
    u32 *arc;
    u32 *p;
    s32 n;
    u32 *t;

    arc = PS1_ADDR(0x80160004);
    arc += a >> 1;
    /* REFACTOR(count): t holds the place of the archive, and then a place
     * that nothing reads. The second set makes cse forget that p is t + 1,
     * so the first ++p stays a separate add. */
    t = (u32 *)((u8 *)PS1_ADDR(0x80160000) + AL(*arc));
    p = t + 1;
    arc = t;
    t = arc + 1;
    n = *arc;
    Lzss_Decode((u8 *)arc + AL(arc[1]), D_80051F04[idx + 2], 0);
    Lzss_Decode((u8 *)arc + AL(*++p), D_80051F04[idx], 0);
    for (; n >= 3; n--) {
        Lzss_Decode((u8 *)arc + AL(*++p), WORK, 0);
        Tex_Load(WORK, idx, 0x13);
    }
    arc = PS1_ADDR(0x80170004);
    arc += b >> 1;
    t = (u32 *)((u8 *)PS1_ADDR(0x80170000) + AL(*arc));
    p = t + 1;
    arc = t;
    t = arc + 1;
    n = *arc;
    Lzss_Decode((u8 *)arc + AL(arc[1]), D_80051F14[idx], 0);
    for (; n >= 2; n--) {
        Lzss_Decode((u8 *)arc + AL(*++p), WORK, 0);
        Tex_Load(WORK, idx, 0x13);
    }
}

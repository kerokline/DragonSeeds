#include "common.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
} PrimFT4;

typedef struct {
    s16 unk[10];
} Struct_800EBEB0;

void Fx_ReadUv(s16 arg0);

extern u16 *gFxReadPtr;
typedef struct {
    u16 unk0;
    u16 unk2;
} Struct_800ECBD0;

extern Struct_800ECBD0 D_800ECBD0;
#define D_800ECBD2 (*(u16 *)((u8 *)&D_800ECBD0 + 2))
extern PrimFT4 *D_800ED010[];
extern PrimFT4 *D_800EC6F0;
extern Struct_800EBEB0 D_800EBEB0[];

/* US 0x800AC548 */
void Fx_InitShotPartsMedium(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    s32 n;
    s32 m;
    PrimFT4 *p;
#ifdef VERSION_JP
    s32 a;
#define AC548_ROW ((a >> 16) * 2 + i)
#else
#define AC548_ROW (arg0 * 2 + i)
#endif

    gFxReadPtr = (u16 *)(arg1 + 0xAE);
    D_800ECBD2 = *gFxReadPtr++;
    gFxReadPtr++;
    for (j = 0; j < (s16)D_800ECBD2; j++) {
        Fx_ReadUv(j);
    }
    /* REFACTOR(weight): raises i above n in global allocation (i in t2, n in t3) */
    do {
        i = 0;
    } while (0);
#ifdef VERSION_JP
    /* REFACTOR(count): a shifted copy of arg0, set before the loop; JP keeps the sll out of the loop */
    a = arg0 << 16;
#endif
    n = D_800ECBD2;
    m = (s16)D_800ECBD2;
loop:
    /* REFACTOR(weight): loop-depth weight for the inner loop without invariant motion; sets the lh/lhu order and t1-t3 */
    do {
        for (j = 0; j < 20; j++) {
            D_800ED010[AC548_ROW][j].tag = 0x09000000;
            p = &D_800ED010[AC548_ROW][j];
            p->rgbc0 = 0x2E808080;
            k = j - j / m * n;
            D_800EC6F0 = p;
            p->uv0 = D_800EBEB0[k].unk[2] + (D_800EBEB0[k].unk[3] << 8) + (D_800EBEB0[k].unk[0] << 16);
            p->uv1 = D_800EBEB0[k].unk[4] + (D_800EBEB0[k].unk[5] << 8) + ((D_800EBEB0[k].unk[1] + 0x20) << 16);
            p->uv2 = D_800EBEB0[k].unk[6] + (D_800EBEB0[k].unk[7] << 8);
            p->uv3 = D_800EBEB0[k].unk[8] + (D_800EBEB0[k].unk[9] << 8);
        }
    } while (0);
    i++;
    if (i < 2) {
        goto loop;
    }
}

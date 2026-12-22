#include "common.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
} Prim;

void Fx_ReadUvSingle(void);

extern u16 *gFxReadPtr;
extern Prim *D_800ED750[][2];
extern Prim *D_800EC6F0;
extern s16 D_800EC040[];

/* US 0x800ADBC4 */
void Fx_InitStormShotParts(s16 arg0, u8 *arg1, s16 arg2) {
    s16 k;
    s16 i;
    s16 j;
    Prim *p;

    for (k = 0; k < 2; k++) {
        if (k == 0) {
            gFxReadPtr = (u16 *)(arg1 + 0x18B0);
        } else {
            gFxReadPtr = (u16 *)(arg1 + 0x18C8);
        }
        gFxReadPtr++;
        Fx_ReadUvSingle();
        for (i = 0; i < 2; i++) {
            for (j = 0; j < arg2; j++) {
                D_800ED750[arg0 * 2 + i][k][j].tag = 0x09000000;
                p = &D_800ED750[arg0 * 2 + i][k][j];
                p->rgbc = 0x2E808080;
                D_800EC6F0 = p;
                p->uv0 = D_800EC040[2] + (D_800EC040[3] << 8) + (D_800EC040[0] << 16);
                p->uv1 = D_800EC040[4] + (D_800EC040[5] << 8) + ((D_800EC040[1] + 0x20) << 16);
                p->uv2 = D_800EC040[6] + (D_800EC040[7] << 8);
                p->uv3 = D_800EC040[8] + (D_800EC040[9] << 8);
            }
        }
    }
}

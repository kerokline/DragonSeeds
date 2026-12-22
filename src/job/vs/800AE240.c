#include "vs.h"

/* US 0x800AE240 */
void Fx_InitChargeFire10(s32 arg0) {
    POLY_FT4 *p;
    s32 i;
    s32 j;
    s16 k;
    PrimUv *src;
    PrimUv *src2;
    POLY_FT4 *base;

    base = (POLY_FT4 *)gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        D_800C9340[k] = base + i * 40;
        D_800C9350[k] = base + 160 + i * 30;
        src = &D_800C4A24;
        for (j = 0, p = D_800C9340[k]; j < 40; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p = D_800C9350[k];
        src2 = &D_800C4A30;
        for (j = 0; j < 30; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src2->unk0;
            *(u32 *)&p->u1 = src2->unk4;
            *(u16 *)&p->u2 = src2->unk8;
            *(u16 *)&p->u3 = src2->unkA;
        }
    }
    gFxPrimAlloc += 280 * sizeof(POLY_FT4);
}

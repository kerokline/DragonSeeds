#include "common.h"
#include "exe.h"
#include "gte.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    s32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} Prim_800B06F4;

/* REFACTOR(view): the number of the active buffer, read as a member of a
   struct. The compiler then reads it again in each pass of the loop. */
typedef struct {
    s16 unk0;
} BufferNo;
#define BUFFER_NO (((BufferNo *)&D_800972FC)->unk0)

/* US 0x800B06F4 */
void Fx_DrawRing8(SVECTOR *arg0, Prim_800B06F4 *arg1, s32 arg2) {
    s32 sxy[16];
    s32 sz[16];
    s16 i;
    s32 z;
    s32 n;
    Prim_800B06F4 *p;
    GsOT *ot;

    for (i = 0; i < 13; i += 3) {
        gte_ldv3c(&arg0[i]);
        gte_rtpt();
        gte_stsxy3c(&sxy[i]);
        gte_stsz3c(&sz[i]);
    }
    gte_ldv0(&arg0[15]);
    gte_rtps();
    gte_stsxy(&sxy[15]);
    gte_stsz(&sz[15]);

    for (i = 0; i < 8; i++) {
        p = &arg1[i];
        p->xy0 = sxy[i * 2];
        p->xy2 = sxy[i * 2 + 1];
        z = sz[i * 2] + sz[i * 2 + 1];
        if (i != 7) {
            p->xy1 = sxy[i * 2 + 2];
            p->xy3 = sxy[i * 2 + 3];
            z += sz[i * 2 + 2] + sz[i * 2 + 3];
        } else {
            p->xy1 = sxy[0];
            p->xy3 = sxy[1];
            z += sz[0] + sz[1];
        }
        p->code = arg2;
        n = z >> 8;
        if ((u32)n < 0x400) {
            ot = &gOt1[BUFFER_NO];
            p->tag.addr = ot->org[n].p;
            ot->org[n].p = (u32)p;
        }
    }
}

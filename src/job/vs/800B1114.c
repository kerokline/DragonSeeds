#include "vs.h"
#include "gte.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    s32 xy0;
    s32 pad0;
    s32 xy1;
    s32 pad1;
    s32 xy2;
    s32 pad2;
} Prim3;

typedef struct {
    P_TAG tag;
    u32 code;
    s32 xy0;
    s32 pad0;
    s32 xy1;
    s32 pad1;
    s32 xy2;
    s32 pad2;
    s32 xy3;
    s32 pad3;
} Prim4;

/* REFACTOR(view): the number of the active buffer, read as a member of a
   struct. The compiler then reads it again in each pass of the loop. */
typedef struct {
    s16 unk0;
} BufferNo;
#define BUFFER_NO (((BufferNo *)&gActiveBuffer)->unk0)

/* US 0x800B1114 */
void Fx_DrawMeshFlat(s16 n, SVECTOR *v, s16 ntri, s16 (*tri)[3], Prim3 *tp, s16 nquad,
                   s16 (*quad)[4], Prim4 *qp, u8 r, u8 g, u8 b) {
    s16 i;
    s16 m;
    u32 c;
    s32 z;
    Prim4 *q;
    GsOT *ot;
    GsOT *ot2;
    s32 *SZ = (s32 *)PS1_ADDR(0x1F800104);
    s32 *SXY;

    i = 0;
    SXY = (s32 *)PS1_ADDR(0x1F800000);
    m = (s16)(n / 3) * 3;
    for (; i < m; i += 3) {
        gte_ldv3c(&v[i]);
        gte_rtpt();
        gte_stsxy3c(&SXY[i]);
        gte_stsz3c(&SZ[i]);
    }
    for (; i < n; i++) {
        gte_ldv0(&v[i]);
        gte_rtps();
        gte_stsxy(&SXY[i]);
        gte_stsz(&SZ[i]);
    }
    c = (b << 16) | (g << 8) | r;
    c |= 0x26000000;
    for (i = 0; i < ntri; i++) {
        tp[i].xy0 = SXY[tri[i][0]];
        tp[i].xy1 = SXY[tri[i][1]];
        tp[i].xy2 = SXY[tri[i][2]];
        z = (SZ[tri[i][0]] + SZ[tri[i][1]] + SZ[tri[i][2]]) / 3;
        z >>= 6;
        q = (Prim4 *)&tp[i];
        q->code = c;
        if ((u32)z < 0x400) {
            ot = &gOt1[BUFFER_NO];
            q->tag.addr = ot->org[z].p;
            ot->org[z].p = PS1_LINK(q);
        }
    }
    c &= 0xFFFFFF;
    c |= 0x2E000000;
    for (i = 0; i < nquad; i++) {
        qp[i].xy0 = SXY[quad[i][0]];
        qp[i].xy1 = SXY[quad[i][1]];
        qp[i].xy2 = SXY[quad[i][2]];
        qp[i].xy3 = SXY[quad[i][3]];
        z = (SZ[quad[i][0]] + SZ[quad[i][1]] + SZ[quad[i][2]] + SZ[quad[i][3]]) / 4;
        z >>= 6;
        qp[i].code = c;
        q = &qp[i];
        if ((u32)z < 0x400) {
            ot2 = &gOt1[BUFFER_NO];
            q->tag.addr = ot2->org[z].p;
            ot2->org[z].p = PS1_LINK(q);
        }
    }
}

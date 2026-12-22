#include "common.h"
#include "gte.h"

/* PsyQ libgte/libgs/libgpu layouts. */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;

typedef struct {
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} POLY_FT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C49E8;

typedef struct {
    s16 unk0[4];
    s16 x, y, z;
} Struct_8008D6A0;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_GT3 or POLY_GT4. */
#define gte_stsxy3_gt3(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 20(%0)\n\t"                                   \
                     "swc2 $14, 32(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void func_80035440(void *arg0, void *arg1, u16 arg2);
void func_8003682C(MATRIX *arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 Fx_CycleColor(s32 arg0);

extern Struct_8005AC80 gOt1[];
extern Struct_8008D6A0 gModelGroundPos;
extern s16 D_800972FC;
extern MATRIX D_800C4770;
extern Struct_800C49E8 D_800C49E8;
extern s16 D_800C78FC[];
extern s16 D_800C9330;
extern s32 gFxPaused;
extern GsDOBJ2 D_800EEF90;
extern s32 gBattlePhase;

/* JP reads the low half of the state word and has no pause test. */
#ifdef VERSION_JP
#define B7C54_RUNNING ((*(u16 *)&gBattlePhase & 0xF) != 7)
#else
#define B7C54_RUNNING ((gBattlePhase & 0xF) != 7 && gFxPaused == 0)
#endif

/* US 0x800B7C54 */
void Fx_DrawVirtualRing(void) {
    POLY_FT4 ft4[1];
    POLY_GT4 gt4;
    SVECTOR sv[4];
    MATRIX m;
    s32 sxy[16];
    POLY_FT3 ft3;
    s32 sz[2];
    POLY_FT4 *p;
    Struct_800C49E8 *src;
    SVECTOR *v;
    SVECTOR *vp;
    s32 *ps;
    s16 *w;
    s32 i;
    s32 k;
    s32 t;
    s16 b;
    s32 j;
    s32 o;
    s32 r;
    s32 ok;
    s32 z;
    s32 c;
    s16 a;

    p = ft4;
    src = &D_800C49E8;
    for (k = 0; k < 1; k++, p++) {
        p->tag = 0x09000000;
        p->code = 0x2E;
        *(u32 *)&p->u0 = src->unk0;
        *(u32 *)&p->u1 = src->unk4;
        *(u16 *)&p->u2 = src->unk8;
        *(u16 *)&p->u3 = src->unkA;
    }
    gt4.tag = 0x0C000000;
    D_800EEF90.coord2->coord = D_800C4770;
    D_800EEF90.coord2->coord.t[0] = gModelGroundPos.x;
    D_800EEF90.coord2->coord.t[1] = gModelGroundPos.y;
    *(u32 *)&gt4.u0 = 0x3F9CE140;
    *(u32 *)&gt4.u1 = 0x27EF40;
    D_800EEF90.coord2->coord.t[2] = gModelGroundPos.z;
    *(s16 *)&gt4.u2 = 0xE100;
    D_800EEF90.coord2->flg = 0;
    *(s16 *)&gt4.u3 = 0xEF00;
    func_800385E0(D_800EEF90.coord2, &m);
    func_800388A0(D_800EEF90.coord2, &m);
    func_8003682C(&m);
    if (B7C54_RUNNING) {
        D_800C9330++;
    }
    r = 600;
    for (i = 0; i < 8; i++) {
        a = (i << 9) + D_800C9330 * 4;
        t = func_800340D0((D_800C78FC[i] << 5) + 0x800) / 64 + 0x80;
        b = a + t;
        sv[0].vx = sv[2].vx = r * func_800340D0(a) / 4096;
        sv[0].vz = sv[2].vz = r * func_800341A0(a) / 4096;
        sv[1].vx = sv[3].vx = r * func_800340D0(b) / 4096;
        sv[1].vz = sv[3].vz = r * func_800341A0(b) / 4096;
        sv[0].vy = sv[1].vy = 500;
        sv[2].vy = sv[3].vy = 50;
        gte_ldv3c(&sv[0]);
        gte_rtpt();
        gte_stsxy3_gt3(&gt4);
        gte_avsz3();
        gte_stsz(&sz[0]);
        gte_ldv0(&sv[3]);
        gte_rtps();
        gte_stsxy(&gt4.x3);
        gte_stsz(&sz[1]);
        *(u32 *)&gt4.r0 = *(u32 *)&gt4.r1 = Fx_CycleColor((D_800C78FC[i] * 4) & 0xFFFC) | 0x3E000000;
        *(u32 *)&gt4.r2 = *(u32 *)&gt4.r3 = Fx_CycleColor((D_800C78FC[i] * 4 + 0x800) & 0xFFFC) | 0x3E000000;
        z = (sz[0] * 3 + sz[1]) >> 8;
        ok = (u32)z < 0x400;
        if (ok) {
            func_80035440(&gt4, &gOt1[D_800972FC], z);
        }
        sv[0].vy = sv[1].vy = 0;
        gte_ldv0(&sv[0]);
        gte_rtps();
        gte_stsxy(&gt4.x0);
        gte_ldv0(&sv[1]);
        gte_rtps();
        gte_stsxy(&gt4.x1);
        if (ok) {
            func_80035440(&gt4, &gOt1[D_800972FC], z);
        }
        if (B7C54_RUNNING) {
            D_800C78FC[i]++;
        }
    }
    r = 700;
    sv[0].vx = sv[0].vy = sv[0].vz = 0;
    sv[1].vy = sv[2].vy = 0;
    gte_ldv0(sv);
    gte_rtps();
    gte_stsxy(&sxy[0]);
    for (i = 0, vp = sv; i < 15; i += 3) {
        a = i * 0x111 + D_800C9330 * 4;
        for (j = 0, v = vp; j < 3; v++, j++, a += 0x111) {
            v->vx = r * func_800340D0(a) / 4096;
            v->vz = r * func_800341A0(a) / 4096;
        }
        gte_ldv3c(vp);
        gte_rtpt();
        o = (i + 1) * 4;
        gte_stsxy3c((s32 *)((u8 *)sxy + o));
    }
    /* REFACTOR(weight): loop notes keep the colour constant before z in sched1, and the tie in local allocation gives it v1 */
    do {
        c = 0x26808080;
    } while (0);
    z = 0x3F6;
    ft3.tag = 0x07000000;
    *(u32 *)&ft3.r0 = c;
    ft3.code = 0x26;
    *(u32 *)&ft3.u0 = 0x3F9CE140;
    *(u32 *)&ft3.u1 = 0x27EF40;
    *(u16 *)&ft3.u2 = 0xE700;
    for (i = 0; i < 15; i++) {
        *(s32 *)&ft3.x0 = (&sxy[1])[i];
        if (i == 14) {
            *(s32 *)&ft3.x1 = sxy[1];
        } else {
            *(s32 *)&ft3.x1 = *(s32 *)((u8 *)sxy + i * 4 + 8);
        }
        *(s32 *)&ft3.x2 = sxy[0];
        func_80035440(&ft3, &gOt1[D_800972FC], z);
    }
}

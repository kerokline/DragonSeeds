#include "common.h"
#include "gte.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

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
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 uv0, w0;
    s16 x1, y1;
    s16 uv1, w1;
    s16 x2, y2;
    s16 uv2, w2;
    s16 x3, y3;
    s16 uv3, w3;
} Poly10;

typedef struct {
    u32 unk0;
    GsCOORDINATE2 *coord2;
    u8 pad[0x138];
} Struct_800EEE50;

typedef struct {
    s16 x, y, z, pad;
} Struct_8008D6A0;

typedef struct {
    s32 unk0;
    u32 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _p1) (((P_TAG *)(_p0))->addr = (u32)(_p1))
#define getaddr(_p) (((P_TAG *)(_p))->addr)

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
} Struct_800C6D38;

typedef struct {
    u8 pad[0x2C];
    s16 unk2C[2];
} Struct_800ED6A0;

void func_80034DD0(SVECTOR *arg0, MATRIX *arg1);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_8003682C(MATRIX *arg0);

extern s16 D_800972FC;
extern Struct_8005AC80 gOt1[];
extern Struct_8008D6A0 gModelGroundPos[];
extern SVECTOR D_800ED028;
extern Struct_800EEE50 D_800EEE50[];
extern s16 gFxChargeTimer[];
extern s16 D_800C9290[][5];
extern s16 D_800C92B0[][5];
extern s16 D_800C6DEC[];
extern s16 D_800C6DF0[];
extern Struct_800C6D38 D_800C6D38[];
extern MATRIX D_800C4770;
extern Poly10 *D_800C9340[];
extern Poly10 *D_800C9350[];
extern s32 gFxPaused;
extern Struct_800ED6A0 gFxOn;
extern Struct_800ED6A0 gFxDone;

/* US 0x800B1B58 */
void Fx_DrawChargeFire10(s32 arg0) {
    SVECTOR sv;
    SVECTOR sv2;
    s32 scr[8];
    MATRIX m;
    MATRIX lw;
    s32 z;
    s32 col;
    s32 sc;
    s32 age;
    s32 a;
    s32 n;
    s16 idx;
    s16 base;
    s16 last;
    s32 i;
    s32 j;
    s32 k;
    s32 s;
    s16 *pk;
    Struct_800EEE50 *obj;
    Struct_8005AC80 *ot;
    Struct_800C6D38 *e;
    Poly10 *p;
    s32 tz;
    s32 len;

    idx = D_800972FC + arg0 * 2;
    obj = &D_800EEE50[arg0];
    if (gFxChargeTimer[arg0] == 0) {
        for (i = 0; i < 5; i++) {
            D_800C9290[arg0][i] = -1;
        }
    }
    for (i = 0; i < 5; i++) {
        if (D_800C9290[arg0][i] != -1) {
#ifndef VERSION_JP
            if (gFxPaused == 0)
#endif
            {
                D_800C9290[arg0][i]++;
            }
            if (D_800C9290[arg0][i] >= 16) {
                D_800C9290[arg0][i] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (D_800C6DEC[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (i = 0; i < 7; i++) {
            if (gFxChargeTimer[arg0] == D_800C6DF0[i]) {
                for (s = 0; s < 5; s++) {
                    if (D_800C9290[arg0][s] == -1) {
                        D_800C9290[arg0][s] = 0;
                        D_800C92B0[arg0][s] = gFxChargeTimer[arg0];
                        break;
                    }
                }
            }
        }
    }
    for (s = 0; s < 5; s++) {
        if (D_800C9290[arg0][s] == -1) {
            continue;
        }
        age = gFxChargeTimer[arg0] - D_800C92B0[arg0][s];
        n = age * 75 + 200;
        if (age < 8) {
            sv.vy = age * 175;
            sc = age * 16;
        } else {
            sv.vy = (16 - age) * 175;
            sc = (16 - age) * 16;
        }
        sv.vy = (16 - age) * 175 * 8 / 16;
        sv.vx = 0;
        sv.vz = n + sv.vy / 4;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = n;
        col = 0x2E000000 | (sc << 16) | (sc << 8) | sc;
        base = s * 8;
        last = base | 7;
        for (i = 7; i >= 0; i--) {
            scr[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            D_800ED028.vx = 0;
            D_800ED028.vy = (i * 512 + age * 64 + gFxChargeTimer[arg0] * 32) & 0xFFF;
            D_800ED028.vz = 0;
            func_80034DD0(&D_800ED028, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[arg0].x;
            obj->coord2->coord.t[1] = gModelGroundPos[arg0].y;
            obj->coord2->coord.t[2] = gModelGroundPos[arg0].z;
            func_800385E0(obj->coord2, &lw);
            func_800388A0(obj->coord2, &lw);
            func_8003682C(&lw);
            gte_ldv0(&sv);
            gte_rtps();
            gte_stsxy(&D_800C9340[idx][base + i].x0);
            D_800C9340[idx][i == 0 ? last : base + (i - 1)].x1 = D_800C9340[idx][base + i].x0;
            D_800C9340[idx][i == 0 ? last : base + (i - 1)].y1 = D_800C9340[idx][base + i].y0;
            gte_stsz(&z);
            scr[i] += z;
            scr[i == 0 ? 7 : i - 1] += z;
            gte_ldv0(&sv2);
            gte_rtps();
            gte_stsxy(&D_800C9340[idx][base + i].x2);
            D_800C9340[idx][i == 0 ? last : base + (i - 1)].x3 = D_800C9340[idx][base + i].x2;
            D_800C9340[idx][i == 0 ? last : base + (i - 1)].y3 = D_800C9340[idx][base + i].y2;
            gte_stsz(&z);
            scr[i] += z;
            scr[i == 0 ? 7 : i - 1] += z;
            *(u32 *)&D_800C9340[idx][base + i].r0 = col;
        }
        for (i = 0; i < 8; i++) {
            z = scr[i] >> 8;
            if ((u32)z < 0x400) {
                setaddr(&D_800C9340[idx][i + base], getaddr(&gOt1[D_800972FC].unk4[z]));
                setaddr(&gOt1[D_800972FC].unk4[z], &D_800C9340[idx][i + base]);
            }
        }
    }
    m = D_800C4770;
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = gModelGroundPos[arg0].x;
    obj->coord2->coord.t[1] = gModelGroundPos[arg0].y;
    obj->coord2->coord.t[2] = gModelGroundPos[arg0].z;
    func_800385E0(obj->coord2, &lw);
    func_800388A0(obj->coord2, &lw);
    func_8003682C(&lw);
    for (i = 0; i < 30; i++) {
        e = &D_800C6D38[i];
        age = gFxChargeTimer[arg0] - e->unk0;
        len = e->unk1;
        if (age > 0 && age < len) {
            sv.vx = e->unk2;
            sv.vy = 1000 + age * 1500 / len;
            sv.vz = e->unk4;
            gte_ldv0(&sv);
            gte_rtps();
            gte_stsxy(&D_800C9350[idx][i].x0);
            gte_stsz(&z);
            a = z;
            tz = a / 4 + 500;
            k = 8000 / tz;
            /* REFACTOR(weight): a dead statement, sc is set again below. Its branch
               splits the basic block after the first divide. */
            sc = age / 8;
            D_800C9350[idx][i].x1 = D_800C9350[idx][i].x0 + k;
            D_800C9350[idx][i].y1 = D_800C9350[idx][i].y0;
            D_800C9350[idx][i].x2 = D_800C9350[idx][i].x0;
            D_800C9350[idx][i].y2 = D_800C9350[idx][i].y0 + 32000 / tz;
            D_800C9350[idx][i].x3 = D_800C9350[idx][i].x0 + k;
            D_800C9350[idx][i].y3 = D_800C9350[idx][i].y0 + 32000 / tz;
            sc = (len - age) * 100 / len;
            *(u32 *)&D_800C9350[idx][i].r0 = 0x2E000000 | (sc << 16) | (sc << 8) | sc;
            z = a >> 6;
            if ((u32)z < 0x400) {
                setaddr(&D_800C9350[idx][i], getaddr(&gOt1[D_800972FC].unk4[z]));
                setaddr(&gOt1[D_800972FC].unk4[z], &D_800C9350[idx][i]);
            }
        }
    }
#ifndef VERSION_JP
    D_800C6DEC[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0)
#endif
    {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 0x25) {
#ifndef VERSION_JP
        D_800C6DEC[arg0] = -1;
#endif
        gFxOn.unk2C[arg0] = 0;
        gFxDone.unk2C[arg0] = 1;
    }
}

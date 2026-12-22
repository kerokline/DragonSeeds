#include "common.h"

/* PsyQ libgte/libgs layouts. */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    void *super;
    void *sub;
} GsCOORDINATE2;

typedef struct {
    s32 vpx, vpy, vpz;
    s32 vrx, vry, vrz;
    s32 rz;
    GsCOORDINATE2 *super;
} GsRVIEW2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_8008C8A0;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
} Rec12;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    SVECTOR rot;
    SVECTOR pos;
} Struct_800EDBE0;

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void Cam_ApplyOrbit(void);
void Cam_StoreView(void);

extern GsCOORDINATE2 gModelCoords[];
extern Struct_800EDBB8 gFighterAnim[];
extern s32 gFighterMotionData[];
extern s32 gCamMode;
extern GsRVIEW2 gCamView;
extern s32 D_8008D610[];
extern Struct_800EDBE0 gCamOrbit;
extern s32 D_800EDB88;
extern s32 D_800C9120[];
extern s32 D_800C9134[];
extern s32 D_800C9148[];
extern s32 D_800C915C[];
extern s32 D_800C9164[];
extern Struct_8008C8A0 gModelHitPos[];
extern s16 D_8009203A;
extern s32 D_800EEE4C;

/* US 0x800C0508 */
void Cam_Update(void) {
    MATRIX m;
    MATRIX m2;
    s32 i;
    s32 anim;
    s32 d;
    s32 a;
    s32 b;
    Rec12 *q;

    for (i = 0; i < 2; i++) {
        gModelCoords[i + 4].coord.t[2] = 0;
        if ((u32)(gFighterAnim[i].unk0 - 1) < 2 || gFighterAnim[i].unk0 == 7 || gFighterAnim[i].unk0 == 10 || gFighterAnim[i].unk0 == 8) {
            s32 p;
            s32 x;

            p = gFighterMotionData[i];
            anim = gFighterAnim[i].unk0;
            /* REFACTOR(weight): the loop notes of this block keep the copy of
               p to q after the load in sched1. */
            do {
                x = *(s32 *)(p + 0x90);
            } while (0);
            q = (Rec12 *)p;
            p = x + gFighterMotionData[i];
            p += anim * 4;
            q = (Rec12 *)(*(s32 *)p + gFighterMotionData[i]);
            d = q[0].unkA - q[gFighterAnim[i].unk4].unkA;
            if (gFighterAnim[i].unk0 == 7 || gFighterAnim[i].unk0 == 10) {
                if (d < 0) {
                    d = 0;
                }
            }
            gModelCoords[i + 4].coord.t[2] = -d;
        }
    }
    a = gCamMode & 0xFFFF;
    switch (a) {
    case 7:
        gCamView.vry = -0x2B2;
        a = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
        b = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
        gCamView.vrz = (a + b) >> 1;
        goto tail;
    case 17:
        gCamView.vry = -0x104;
        a = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
        b = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
        gCamView.vrz = (a + b) >> 1;
        goto tail;
    case 0:
        a = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
        b = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
        gCamView.vry = (-(gFighterAnim[0].unk10 + gFighterAnim[1].unk10) >> 1) - 0x104;
        gCamView.vrz = (a + b) >> 1;
    tail:
        a = b - a;
        b = D_800EDB88 - (0xAF0 - a);
        D_8008D610[6] = b + (func_800340D0(gCamOrbit.rot.vy & 0x7FF) >> 1);
        func_800385E0(&gModelCoords[4], &m);
        gModelCoords[4].flg = 0;
        func_800385E0(&gModelCoords[5], &m2);
        gModelCoords[5].flg = 0;
        a = gModelCoords[0].coord.t[0] + gModelCoords[4].coord.t[0];
        b = gModelCoords[1].coord.t[0] - gModelCoords[5].coord.t[0];
        gCamView.vrx = (a + b) >> 1;
        gCamOrbit.pos.vz = D_8008D610[6];
        Cam_ApplyOrbit();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        gCamView.vrx = gModelCoords[(gCamMode & 1) ^ 1].coord.t[0];
        gCamView.vry = -gFighterAnim[(gCamMode & 1) ^ 1].unk10 - D_800C9148[gCamMode & 0xF];
        gCamView.vrz = gModelCoords[(gCamMode & 1) ^ 1].coord.t[2];
        gCamOrbit.rot.vx = D_800C9120[gCamMode & 0xF];
        gCamOrbit.rot.vy = D_800C9134[gCamMode & 0xF];
        gCamOrbit.pos.vz = 0xDAC;
        Cam_ApplyOrbit();
        break;
    case 22:
    case 23:
        if (gFighterAnim[gCamMode & 1].unk4 == 2) {
            gCamView.vry = -gFighterAnim[gCamMode & 1].unk10;
        }
        if ((u32)(gFighterAnim[gCamMode & 1].unk4 - 0x23) < 0x1A) {
            gCamView.vry += 0x16;
        }
        goto case20;
    case 18:
    case 19:
        q = (Rec12 *)((s32)((s16 *)gFighterMotionData[gCamMode & 1] + (gFighterAnim[gCamMode & 1].unk4 * 3 + 1)) +
                      *(s32 *)(gFighterMotionData[gCamMode & 1] + 0x80));
        gCamView.vry = -*(s16 *)q;
    case 20:
    case 21:
    case20:
        if (gCamMode & 1) {
            gCamView.vrz = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
        } else {
            gCamView.vrz = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
        }
    case 8:
    case 9:
        gCamView.vrx = gModelCoords[gCamMode & 1].coord.t[0];
        if (gCamMode >= 0) {
            D_8008D610[6] = 0xDAC;
            gCamOrbit.pos.vz = D_8008D610[6];
            gCamView.vry = -gModelHitPos[gCamMode & 1].unk2;
            if (gCamMode & 1) {
                gCamView.vrz = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
            } else {
                gCamView.vrz = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
            }
            gCamMode |= 0x80000000;
            Cam_ApplyOrbit();
        }
        break;
    case 10:
        D_8008D610[22] = (D_8008D610[22] + 8) & 0xFFF;
        a = func_800340D0(D_8008D610[22]);
        b = func_800341A0(D_8008D610[22]);
        gCamView.vpx = 0;
        gCamView.vpy = -2000;
        gCamView.vpz = 0;
        gCamView.vrx = a * 3000 >> 12;
        gCamView.vry = -2000;
        gCamView.vrz = b * 3000 >> 12;
    case 11:
        Cam_StoreView();
        break;
    case 12:
        break;
    case 13:
    case 14:
        if (!(gCamMode & 0x80000000)) {
            a = gModelCoords[gCamMode - 9].coord.t[0];
            d = gModelCoords[gCamMode - 9].coord.t[2];
            gModelCoords[gCamMode - 9].coord.t[0] += D_800C9164[gCamMode - 12];
            gModelCoords[gCamMode - 9].coord.t[2] -= 3000;
            func_800385E0(&gModelCoords[gCamMode] - 9, &m);
            gCamView.vpx = m.t[0];
            gCamView.vpy = -0x2E4 - gFighterAnim[(gCamMode & 1) ^ 1].unk10;
            gCamView.vpz = m.t[2];
            gModelCoords[gCamMode - 9].coord.t[2] = d;
            gModelCoords[gCamMode - 9].coord.t[0] = a;
            gModelCoords[gCamMode - 9].flg = 0;
            a = gModelCoords[D_800C915C[gCamMode - 13]].coord.t[0];
            gModelCoords[D_800C915C[gCamMode - 13]].coord.t[0] += D_800C9164[gCamMode - 10];
            func_800385E0(&gModelCoords[D_800C915C[gCamMode - 13]], &m2);
            gCamView.vrx = m2.t[0];
            gCamView.vry = 0x104 - gFighterAnim[gCamMode & 1].unk10;
            gCamView.vrz = m2.t[2];
            gModelCoords[D_800C915C[gCamMode - 13]].coord.t[0] = a;
            gModelCoords[D_800C915C[gCamMode - 13]].flg = 0;
            gCamMode |= 0x80000000;
            Cam_StoreView();
        }
        break;
    case 15:
    case 16:
        D_8008D610[6] = 0xDAC;
        gCamOrbit.pos.vz = D_8008D610[6];
        Cam_ApplyOrbit();
        break;
    default:
        a = D_8009203A - D_800EEE4C;
        D_8008D610[5] -= a;
        a = D_8008D610[6];
        D_800EEE4C = D_8009203A;
        gCamView.vpx = (func_800341A0(D_8008D610[5]) * a >> 12) + gCamView.vrx;
        gCamView.vpz = (func_800340D0(D_8008D610[5]) * a >> 12) + gCamView.vrz;
        break;
    }
}

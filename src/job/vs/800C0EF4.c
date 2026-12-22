#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDB80;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EDBE0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_8008C8A0;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct_8008A790;

s32 func_800341A0(s32 a);
s32 func_80049D70(void);

extern s32 gCamOrbitMotion;
extern Struct_800EDB80 D_800EDB80;
extern Struct_800EDBE0 gCamOrbit;
extern Struct_800EDBB8 gFighterAnim[];
extern s32 D_800C9178[];
extern s32 D_800C9188[];
extern s32 gCamMode;
extern GsCOORDINATE2 gModelCoords[];
extern Struct_8008C8A0 gModelHitPos[];
extern Struct_8008A790 gCamView;

/* US 0x800C0EF4. One local, m, holds the state and then the random index.
   With a new local for the index, its register is v0, not v1. */
void Cam_StepOrbit(void) {
    s32 a;
    s32 s;
    s32 m;

    m = gCamOrbitMotion;
    switch (m) {
    case 1:
        a = (D_800EDB80.unk0 + 8) & 0xFFF;
        D_800EDB80.unk0 = a;
        if (a == 0 || a == 0x800) {
            m = func_80049D70() & 3;
            D_800EDB80.unk4 = D_800C9178[m];
        }
        gCamOrbit.unk2 = ((func_800341A0(D_800EDB80.unk0) * 0x2E8 >> 12) + 0x400) & 0xFFF;
        gCamOrbit.unk0 = D_800EDB80.unk4 +
                          (D_800EDB80.unk4 * func_800341A0((D_800EDB80.unk0 * 2 + 0x800) & 0xFFE) >> 12);
        break;
    case 4:
        gCamOrbit.unk2 = (gCamOrbit.unk2 + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.unk0 = 0xC0;
        s = gCamMode & 1;
        gCamView.unkC = gModelCoords[gCamMode - 8].t[0];
        gCamView.unk10 = -gModelHitPos[s].unk2;
        if (s != 0) {
            gCamView.unk14 = gModelCoords[1].t[2] - gModelCoords[5].t[2];
        } else {
            gCamView.unk14 = gModelCoords[0].t[2] + gModelCoords[4].t[2];
        }
        break;
    case 5:
        gCamView.unkC = gModelCoords[gCamMode & 1].t[0];
        gCamView.unk10 = -gFighterAnim[gCamMode & 1].unk10;
        gCamOrbitMotion = 6;
        gCamView.unk14 = gModelCoords[gCamMode & 1].t[2];
        /* fallthrough */
    case 6:
        gCamOrbit.unk2 = (gCamOrbit.unk2 + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.unk0 = 0xC0;
        break;
    }
}

#include "common.h"
#include "exe.h"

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

s32 rcos(s32 a);
s32 rand(void);

extern s32 gCamOrbitMotion;
extern Struct_800EDB80 D_800EDB80;
extern Struct_800EDBE0 gCamOrbit;
extern Struct_800EDBB8 gFighterAnim[];
extern s32 D_800C9178[];
extern s32 D_800C9188[];
extern s32 gCamMode;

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
            m = rand() & 3;
            D_800EDB80.unk4 = D_800C9178[m];
        }
        gCamOrbit.unk2 = ((rcos(D_800EDB80.unk0) * 0x2E8 >> 12) + 0x400) & 0xFFF;
        gCamOrbit.unk0 = D_800EDB80.unk4 +
                          (D_800EDB80.unk4 * rcos((D_800EDB80.unk0 * 2 + 0x800) & 0xFFE) >> 12);
        break;
    case 4:
        gCamOrbit.unk2 = (gCamOrbit.unk2 + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.unk0 = 0xC0;
        s = gCamMode & 1;
        gCamView.vrx = gModelCoords[gCamMode - 8].coord.t[0];
        gCamView.vry = -gModelHitPos[s].vy;
        if (s != 0) {
            gCamView.vrz = gModelCoords[1].coord.t[2] - gModelCoords[5].coord.t[2];
        } else {
            gCamView.vrz = gModelCoords[0].coord.t[2] + gModelCoords[4].coord.t[2];
        }
        break;
    case 5:
        gCamView.vrx = gModelCoords[gCamMode & 1].coord.t[0];
        gCamView.vry = -gFighterAnim[gCamMode & 1].unk10;
        gCamOrbitMotion = 6;
        gCamView.vrz = gModelCoords[gCamMode & 1].coord.t[2];
        /* fallthrough */
    case 6:
        gCamOrbit.unk2 = (gCamOrbit.unk2 + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.unk0 = 0xC0;
        break;
    }
}

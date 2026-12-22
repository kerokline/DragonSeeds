#include "vs.h"

s32 rcos(s32 a);
s32 rand(void);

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
        gCamOrbit.rot.vy = ((rcos(D_800EDB80.unk0) * 0x2E8 >> 12) + 0x400) & 0xFFF;
        gCamOrbit.rot.vx = D_800EDB80.unk4 +
                          (D_800EDB80.unk4 * rcos((D_800EDB80.unk0 * 2 + 0x800) & 0xFFE) >> 12);
        break;
    case 4:
        gCamOrbit.rot.vy = (gCamOrbit.rot.vy + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.rot.vx = 0xC0;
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
        gCamOrbit.rot.vy = (gCamOrbit.rot.vy + D_800C9188[gCamMode & 1]) & 0xFFF;
        gCamOrbit.rot.vx = 0xC0;
        break;
    }
}

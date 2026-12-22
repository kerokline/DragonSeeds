#include "common.h"
#include "exe.h"

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);

extern s16 gFxSeq[];
extern s32 gEvadeState;
extern s32 gBattleFlags;

/* US 0x800BCB40 */
void Battle_EvadeRealign(void) {
    s32 x;
    s32 z;
    s32 r;
    s32 t;
    s32 u;

    if (gFxSeq[0] == -1 && gFxSeq[1] == gFxSeq[0]) {
        if (gEvadeState < 0) {
            x = gModelCoords[2].coord.t[0];
            z = gModelCoords[2].coord.t[2];
            gEvadeState &= 0x7FFFFFFF;
            D_8008D610[22] = 5;
            r = D_8008D610[2] * 500 + 0x8FC;
            if (gModelCoords[1].coord.t[2] == 0) {
                t = ((r * rsin(gModelRots[2].vy + 0x800)) >> 12) + x;
                u = ((r * rcos(gModelRots[2].vy + 0x800)) >> 12) + z;
                x += (t - x) / 2;
                gModelCoords[0].coord.t[2] >>= 1;
                gModelCoords[1].coord.t[2] = -gModelCoords[0].coord.t[2];
                z += (u - z) / 2;
            }
            if (gModelCoords[0].coord.t[2] == 0) {
                t = ((r * rsin(gModelRots[2].vy)) >> 12) + x;
                u = ((r * rcos(gModelRots[2].vy)) >> 12) + z;
                x += (t - x) / 2;
                gModelCoords[1].coord.t[2] >>= 1;
                gModelCoords[0].coord.t[2] = -gModelCoords[1].coord.t[2];
                z += (u - z) / 2;
            }
            gModelCoords[2].coord.t[0] = x;
            gModelCoords[2].coord.t[2] = z;
        }
        if (D_8008D610[22] >= 0) {
            if (gModelRots[0].vy == 0x800 && gModelRots[1].vy != 0) {
                gModelRots[1].vy -= 0x40;
                if (gModelRots[1].vy > 0) {
                    return;
                }
                gModelRots[1].vy = 0;
                D_8008D610[22] = -1;
                gEvadeState = 0;
                gBattleFlags &= ~0x200;
            }
            if (gModelRots[1].vy == 0 && gModelRots[0].vy != 0x800) {
                gModelRots[0].vy += 0x40;
                if (gModelRots[0].vy >= 0x800) {
                    gModelRots[0].vy = 0x800;
                    D_8008D610[22] = -1;
                    gEvadeState = 0;
                    gBattleFlags &= ~0x400;
                }
            }
        }
    }
}

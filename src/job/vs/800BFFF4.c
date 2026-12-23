#include "vs.h"

void Coord_SetRotation(SVECTOR *arg0, GsCOORDINATE2 *arg1);
void Model_PoseAndDraw(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4);
void Fx_StartEffects(s32 arg0);
void Fx_DrawFighterEffects(s16 arg0);

/* US 0x800BFFF4 */
void Fighter_DrawBoth(void) {
    s32 i;

    gFxAuraType[0] = 0;
    gFxAuraType[1] = 0;
    for (i = 0; i < 2; i++) {
        Coord_SetRotation(&gModelRots[i], &gModelCoords[i]);
        if (D_8008D610[18] != D_800C790C[i] && D_8008D610[18] != D_800C790C[i + 2] &&
            (s16)D_8008D610[18] != D_800C790C[i + 4] && (s16)D_8008D610[18] != D_800C790C[i + 6] &&
            (s16)D_8008D610[18] != D_800C790C[i + 8] && (s16)D_8008D610[18] != D_800C790C[i + 10]) {
            Model_PoseAndDraw(gFighterAnim[i].unk0, gFighterAnim[i].unk4, gFighterMotionData[i], PS1_ADDR(0x801A2000), i);
            if (D_800EE5B8[i].unk3C == 10 && gFighterAnim[i].unk0 >= 0 &&
                (gFighterAnim[i].unk0 < 3 || gFighterAnim[i].unk0 == 6)) {
                gFxAuraType[i] = D_800EE5B8[i].unk0 + 1;
            }
        }
    }
    Fx_StartEffects((gBattleFlags >> 9) & 3);
    for (i = 0; i < 2; i++) {
        if (D_8008D610[18] != D_800C790C[i]) {
            Fx_DrawFighterEffects(i);
        }
    }
    Coord_SetRotation(&gModelRots[2], &gModelCoords[2]);
    Coord_SetRotation(&gModelRots[3], &gModelCoords[3]);
    D_8008D610[18] = gCamMode;
}

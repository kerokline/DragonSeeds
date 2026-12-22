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
    u16 unk0;
    u8 pad2[0x3A];
    s32 unk3C;
} Struct_800EE5B8;

void Coord_SetRotation(SVECTOR *arg0, GsCOORDINATE2 *arg1);
void Model_PoseAndDraw(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Fx_StartEffects(s32 arg0);
void Fx_DrawFighterEffects(s16 arg0);

extern s16 gFxAuraType[];
extern s32 D_800C790C[];
extern Struct_800EDBB8 gFighterAnim[];
extern s32 gFighterMotionData[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleFlags;
extern s32 gCamMode;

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
            Model_PoseAndDraw(gFighterAnim[i].unk0, gFighterAnim[i].unk4, gFighterMotionData[i], 0x801A2000, i);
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

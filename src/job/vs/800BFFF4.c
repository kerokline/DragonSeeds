#include "common.h"

typedef struct {
    u8 unk0[8];
} Struct_80092028;

typedef struct {
    u8 unk0[0x50];
} Struct_80091DF8;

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

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
} Struct_8008D610;

void Coord_SetRotation(Struct_80092028 *arg0, Struct_80091DF8 *arg1);
void Model_PoseAndDraw(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Fx_StartEffects(s32 arg0);
void Fx_DrawFighterEffects(s16 arg0);

extern s16 gFxAuraType[];
extern Struct_8008D610 D_8008D610;
extern s32 D_800C790C[];
extern Struct_80092028 gModelRots[];
extern Struct_80091DF8 gModelCoords[];
extern Struct_800EDBB8 gFighterAnim[];
extern s32 gFighterMotionData[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleFlags;
extern Struct_80092028 D_80092038[];
extern Struct_80091DF8 D_80091E98[];
extern s32 gCamMode;
extern s32 D_8008D658;

/* US 0x800BFFF4 */
void Fighter_DrawBoth(void) {
    s32 i;

    gFxAuraType[0] = 0;
    gFxAuraType[1] = 0;
    for (i = 0; i < 2; i++) {
        Coord_SetRotation(&gModelRots[i], &gModelCoords[i]);
        if (D_8008D610.unk48 != D_800C790C[i] && D_8008D610.unk48 != D_800C790C[i + 2] &&
            (s16)D_8008D610.unk48 != D_800C790C[i + 4] && (s16)D_8008D610.unk48 != D_800C790C[i + 6] &&
            (s16)D_8008D610.unk48 != D_800C790C[i + 8] && (s16)D_8008D610.unk48 != D_800C790C[i + 10]) {
            Model_PoseAndDraw(gFighterAnim[i].unk0, gFighterAnim[i].unk4, gFighterMotionData[i], 0x801A2000, i);
            if (D_800EE5B8[i].unk3C == 10 && gFighterAnim[i].unk0 >= 0 &&
                (gFighterAnim[i].unk0 < 3 || gFighterAnim[i].unk0 == 6)) {
                gFxAuraType[i] = D_800EE5B8[i].unk0 + 1;
            }
        }
    }
    Fx_StartEffects((gBattleFlags >> 9) & 3);
    for (i = 0; i < 2; i++) {
        if (D_8008D610.unk48 != D_800C790C[i]) {
            Fx_DrawFighterEffects(i);
        }
    }
    Coord_SetRotation(&D_80092038[0], &D_80091E98[0]);
    Coord_SetRotation(&D_80092038[1], &D_80091E98[1]);
    D_8008D658 = gCamMode;
}

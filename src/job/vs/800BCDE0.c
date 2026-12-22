#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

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
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Struct_800EEDF8;

s32 func_800341A0(s32 a);
s32 func_800340D0(s32 a);

extern s32 gEvadeState;
extern Struct_800EDBB8 gFighterAnim[];
extern u8 D_800C8E1C[];
extern s32 D_8008D610[];
extern s16 D_8009203A;
extern GsCOORDINATE2 gModelCoords[];
extern Struct_800EEDF8 gFighterStatus[];
extern s32 gBattleRound;
extern s32 gCommands[][2];
extern s32 gPendingDamage[];
extern s32 gCamMode;
extern s32 D_800884A4;
extern s32 gBattleFlags;
extern s32 gSeRequest[];
extern s32 D_800C8E14[];
extern SVECTOR gModelRots[];
extern s32 D_800C8E3C[];
extern s32 gCamOrbitMotion;
extern s32 gFlashMode;
extern u16 D_8008D664;

/* US 0x800BCDE0 */
void Battle_EvadeCircle(void) {
    s32 s;
    s32 o;
    s32 r;
    s32 a;
    s32 v;
    s32 w;

    s = gEvadeState & 1;
    if (gFighterAnim[s].unk4 < D_800C8E1C[gFighterAnim[s].unk0]) {
        return;
    }
    if (gEvadeState < 0) {
        gEvadeState &= 0x7FFFFFFF;
        D_8008D610[22] = 20;
        a = D_8009203A;
        D_8008D610[21] = a;
        r = gModelCoords[s].t[2];
        o = s ^ 1;
        gModelCoords[o].t[2] -= r;
        gModelCoords[s].t[2] = 0;
        v = (r * func_800341A0(a)) >> 12;
        w = (r * func_800340D0(a)) >> 12;
        gModelCoords[2].t[2] += v;
        gModelCoords[2].t[0] += w;
        gFighterStatus[o].unk18++;
        if (gCommands[s][gBattleRound] == 3) {
            gFighterStatus[s].unkC--;
        } else {
            gFighterStatus[s].unk10--;
        }
        gPendingDamage[s ^ 1] = -1;
        gCamMode = s + 13;
        D_800884A4 = 0;
#ifdef VERSION_JP
        gBattleFlags |= 0x00100000;
#endif
        if (gCommands[0][gBattleRound] == 4 || gCommands[1][gBattleRound] == 4) {
            gBattleFlags &= ~0x02000000;
        }
        gSeRequest[s] = D_800C8E14[s];
    }
    if (D_8008D610[22] >= 0) {
        D_8008D610[22]--;
        gModelRots[2].vy += D_800C8E3C[s];
    } else {
        gCamMode = 0;
        gCamOrbitMotion = 1;
        D_800884A4 = -1;
#ifdef VERSION_JP
        gBattleFlags &= ~0x00100000;
#endif
        gEvadeState = 0x80000004;
        if (gFlashMode == 3) {
            gFlashMode = -1;
        }
    }
    gModelRots[s].vy = D_8008D664 - gModelRots[2].vy + D_800C8E3C[s + 2];
}

#include "common.h"

/*
 * One record of gSave, 0x82 bytes, at 0x320 + idx * 0x82 + pl * 0x1000.
 * JP: 0x72 bytes, at 0x310 + idx * 0x72 + pl * 0xD80. The JP name field
 * is 0x10 bytes shorter, so each field after unk2 is 0x10 lower.
 */
typedef struct {
#ifdef VERSION_JP
    u8 pad[0x310];
#else
    u8 pad[0x320];
#endif
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 unk2;
#ifdef VERSION_JP
    /* 0x03 */ u8 pad3[0x27];
#else
    /* 0x03 */ u8 pad3[0x37];
#endif
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ u8 pad3C[0xA];
    /* 0x46 */ u16 unk46;
    /* 0x48 */ u8 pad48[0x18];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 pad61;
    /* 0x62 */ u16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0xC];
    /* 0x72 */ u8 unk72;
    /* 0x73 */ u8 pad73[3];
    /* 0x76 */ u8 unk76;
    /* 0x77 */ u8 pad77;
    /* 0x78 */ u8 unk78;
    /* 0x79 */ u8 pad79[3];
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ u8 pad80[2];
} Rec;

#ifdef VERSION_JP
#define RECI(pl, idx) ((Rec *)((u8 *)&gSave + (idx) * 0x72 + (pl) * 0xD80))
#else
#define RECI(pl, idx) ((Rec *)((u8 *)&gSave + (idx) * 0x82 + (pl) * 0x1000))
#endif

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
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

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

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 t[3];
    s32 r[3];
} Struct_800C8F88;

typedef struct {
    s16 vx, vy, vz, pad;
} SVec;

/* A PsyQ GsCOORDINATE2 (libgs.h layout). */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s32 t[3];
    u8 rest[0x50 - 0x24];
} Coord2;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
} Struct_8008A998;

void Snd_PlayXa(s32 arg0);
s32 func_80049D70(void);
void Battle_InitCoords(void);
void Cam_Init(void);
void Battle_InitLights(void);
void Battle_InitArenaPolys(void);
void Fighter_SetAnim(s32 arg0, s32 arg1);
void func_80045EB0(s32 arg0, s32 arg1);
s32 func_80045F50(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b);
void func_80045E70(s32 arg0);
void Fighter_InitModels(void);

extern s16 gBattleSetup[];
extern s16 D_80084342;

/* JP reads the mode at the end as gBattleSetup[1], from the array base. */
#ifdef VERSION_JP
#define VS_MODE gBattleSetup[1]
#else
#define VS_MODE D_80084342
#endif
extern u8 gSave[];
extern u8 gOptions[];
extern s32 gCamView[];
extern Struct_8008A998 gBattleCtx;
extern s32 D_8008D610[];
extern Coord2 gModelCoords[];
extern SVec gModelRots[];
extern s32 D_800938AC;
extern Struct_800C8F88 D_800C8F88[];
#ifdef VERSION_JP
extern s32 D_800C9018[][5];
#else
extern s32 D_800C9018[];
#endif
extern s32 D_800C907C[];
extern u8 D_800C908C[][5];
extern s16 gVirtualBattle;
extern s32 gFlashMode;
extern s32 gEvadeState;
extern s16 gFxSeq[];
extern s32 D_800EDB80[];
extern Pair gCommandInput[];
extern s32 D_800EDBA0;
extern Pair gVibration[];
extern s16 gCamOrbit[];
extern s32 D_800EDBF0;
extern s32 D_800EDBF8;
extern s32 gBattleFlags;
extern s16 D_800EE0C0[];
extern s32 D_800EE0E8[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleTurn;
extern Struct_800EEDF8 gFighterStatus[];
extern s16 gAiMood[];
extern s32 gCamMode;
extern s32 gBattlePhase;
extern s32 gBattlePausedPhase;

/* US 0x800BEA9C */
void Battle_Init(void) {
    s32 i;
    s32 x;
    s32 k;
    s16 *q;
    s32 *t;
    s32 *u;
    s32 *w;

    switch (D_80084342) {
    case 0:
        Snd_PlayXa(0x150000);
        D_800938AC = 0x150000;
        break;
#ifdef VERSION_JP
    case 1:
        x = D_800C9018[gBattleCtx.unk8][gBattleCtx.unkC];
        goto set;
    case 2:
    case 3:
        i = func_80049D70() & 3;
        x = D_800C907C[i];
    set:
        D_800938AC = x;
#else
    case 1:
        /* REFACTOR(count): a local for the table base, local to this case, gives the base its own register. */
        u = D_800C9018;
        t = &u[gBattleCtx.unk8 * 5 + gBattleCtx.unkC];
        goto set;
    case 2:
    case 3:
        i = func_80049D70() & 3;
        /* REFACTOR(count): a second base local, as in case 1. */
        w = D_800C907C;
        /* REFACTOR(weight): raises the scaled index above w in local allocation */
        do {
            k = i << 2;
        } while (0);
        t = (s32 *)((u8 *)w + k);
    set:
        x = *t;
        D_800938AC = x;
#endif
        Snd_PlayXa(x);
        break;
    }
    Battle_InitCoords();
    Cam_Init();
    Battle_InitLights();
    Battle_InitArenaPolys();
    Fighter_SetAnim(0, 0);
    Fighter_SetAnim(1, 0);
    func_80045EB0(0x380, 0x100);
    func_80045E70(func_80045F50(-0x96, -0x44, 0x100, 0xB0, 0, 0x200));
    for (i = 0; i < 5; i++) {
        gModelCoords[i].t[0] = D_800C8F88[i].t[0];
        gModelCoords[i].t[1] = D_800C8F88[i].t[1];
        gModelCoords[i].t[2] = D_800C8F88[i].t[2];
        gModelRots[i].vx = D_800C8F88[i].r[0];
        gModelRots[i].vy = D_800C8F88[i].r[1];
        gModelRots[i].vz = D_800C8F88[i].r[2];
    }
    gBattlePhase = 0x80000002;
    gEvadeState = 0;
    D_800EDBA0 = 0;
    D_800EDBF0 = 1;
    D_800EE0C0[0] = D_800C908C[gBattleCtx.unk8][gBattleCtx.unkC];
    i = func_80049D70() & 0xFF;
    i = i * 5 >> 8;
    D_800EE0C0[1] = i;
    i = func_80049D70() & 0xFF;
    i = i * 5 >> 8;
    D_800EE0C0[2] = i;
    D_800EE0E8[0] = gOptions[0] & 1;
    D_800EE0E8[1] = (gOptions[0] >> 4) & 1;
    D_800EE0E8[2] = gOptions[1];
    D_800EE0E8[3] = gOptions[2];
    D_800EE0E8[4] = gOptions[3];
    for (i = 0; i < 2; i++) {
        q = &gBattleSetup[i];
        D_800EE5B8[i].unk0 = RECI(i, q[4])->unk2;
        D_800EE5B8[i].unkC = RECI(i, q[4])->unk3A;
        D_800EE5B8[i].unk1C = (s16)((s16)RECI(i, q[4])->unk62 / 5);
        D_800EE5B8[i].unk24 = RECI(i, q[4])->unk64;
        D_800EE5B8[i].unk8 = (s16)((s16)RECI(i, q[4])->unk46 / 7);
        D_800EE5B8[i].unk4 = RECI(i, q[4])->unk60;
        D_800EE5B8[i].unk2C = RECI(i, q[4])->unk78;
        D_800EE5B8[i].unk30 = 100 - RECI(i, q[4])->unk76;
        D_800EE5B8[i].unk28 = RECI(i, q[4])->unk72;
        D_800EE5B8[i].unk34 = -1;
        D_800EE5B8[i].unk38 = RECI(i, q[4])->unk7C;
        if (D_800EE5B8[i].unk38 >= 10) {
            D_800EE5B8[i].unk38 -= 10;
        }
        D_800EE5B8[i].unk3C = RECI(i, q[4])->unk7E;
        gCommandInput[i].unk0 = -1;
        gCommandInput[i].unk4 = -1;
        gVibration[i].unk0 = -1;
        gVibration[i].unk4 = -1;
        gFxSeq[i] = -1;
        gAiMood[i] = -1;
        gFighterStatus[i].unk0 = D_800EE5B8[i].unkC;
        gFighterStatus[i].unk4 = D_800EE5B8[i].unk8;
        gFighterStatus[i].unk8 = D_800EE5B8[i].unk2C;
        gFighterStatus[i].unkC = 0;
        gFighterStatus[i].unk10 = 0;
        gFighterStatus[i].unk14 = 0;
        gFighterStatus[i].unk18 = 0;
        gFighterStatus[i].unk1C = 0;
    }
    gVirtualBattle = 0;
    if (gBattleCtx.unk8 == 4 && gBattleCtx.unkC == 3) {
        gVirtualBattle = 1;
    }
    Fighter_InitModels();
    gBattleTurn = 0;
    D_8008D610[2] = 1;
    D_8008D610[3] = 0;
    D_8008D610[4] = 0;
    D_8008D610[15] = 0x10001;
    D_8008D610[5] = 0xC80;
    D_8008D610[6] = 0xDAC;
    D_8008D610[10] = 0xC80;
    gCamMode = 0;
    D_8008D610[11] = 0;
    D_8008D610[12] = 0;
    D_8008D610[13] = 0;
    D_8008D610[14] = 0;
    D_8008D610[16] = 0;
    D_8008D610[17] = 0;
    D_8008D610[18] = 0;
    D_800EDB80[2] = 0xDAC;
    D_800EDB80[3] = 0;
    gCamOrbit[0] = 0;
    gCamOrbit[1] = 0x6E8;
    gCamOrbit[2] = 0;
    gCamOrbit[4] = 0;
    gCamOrbit[5] = 0;
    gCamOrbit[6] = 0;
    gFlashMode = -1;
#ifndef VERSION_JP
    gBattlePausedPhase = -1;
#endif
    D_800EDBF8 = 0;
    gBattleFlags = 0x02000003;
    D_8008D610[8] = gCamView[3];
    D_8008D610[9] = gCamView[5];
    if (VS_MODE == 3) {
        gBattleFlags = 0x03000003;
        D_800EE0E8[0] = 0;
        D_800EE0E8[1] = 0;
        D_800EE0E8[2] = VS_MODE;
        D_800EE0E8[3] = VS_MODE;
        D_800EE0E8[4] = 0;
    }
    if (D_800EE0E8[0] == 1) {
        gBattleFlags |= 0x20;
    }
    if (D_800EE0E8[1] == 1) {
        gBattleFlags |= 0x40;
    }
    if (D_800EE0E8[3] > 0) {
        gBattleFlags |= 8;
    }
    if (D_800EE0E8[3] >= 2) {
        gBattleFlags |= 0x10;
    }
    if (D_800EE0E8[3] >= 3) {
        gBattleFlags |= 0x2000;
    }
    if (D_800EE0E8[4] == 1) {
        gBattleFlags |= 0x800000;
    }
#ifdef VERSION_JP
    if (VS_MODE == 0) {
        gBattleFlags |= 4;
    }
#endif
    D_8008D610[0] = 0xE10;
}

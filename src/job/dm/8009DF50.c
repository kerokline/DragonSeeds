#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A950_t;

/* The field names are the US offsets. JP (JP disc) has another layout of
   D_80084350: the fields from 0x322 are 0x10 lower, the fields from 0x35A
   are 0x20 lower, and an element is 0xD80 bytes. */
#ifdef VERSION_JP
#define FIGHTER_A 0x10
#define FIGHTER_B 0x20
#define FIGHTER_SIZE 0xD80
#else
#define FIGHTER_A 0
#define FIGHTER_B 0
#define FIGHTER_SIZE 0x1000
#endif

typedef struct {
    u8 pad0[0x322 - FIGHTER_A];
    u8 unk322;
    u8 pad323[0x35A - 0x323 - (FIGHTER_B - FIGHTER_A)];
    s16 unk35A;
    u8 pad35C[0x366 - 0x35C];
    s16 unk366;
    u8 pad368[0x380 - 0x368];
    u8 unk380;
    u8 pad381;
    s16 unk382;
    s16 unk384;
    u8 pad386[0x38F - 0x386];
    u8 unk38F;
    u8 unk390;
    u8 pad391;
    u8 unk392;
    u8 unk393;
    u8 unk394;
    u8 unk395;
    u8 unk396;
    u8 pad397;
    u8 unk398;
    u8 unk399;
    u8 unk39A;
    u8 pad39B;
    s16 unk39C;
    s16 unk39E;
    u8 pad3A0[FIGHTER_SIZE - 0x3A0 + FIGHTER_B];
} Fighter;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Pick;

typedef struct {
    u8 unk0[8];
} Stats;

typedef struct {
    u8 unk0[12];
} Move;

extern D_8008A950_t D_8008A950;
extern Fighter D_80084350[];
extern D_80084340_t D_80084340;
extern Pick D_800AFD90[];
extern Stats D_800AFDC0[];
extern Move D_800AA634[];
extern Move D_800AAAF0[];
extern u8 D_800AFD8C[];
extern s32 D_8008A998[];
s32 func_800149F4(s32);

/* US 0x8009DF50 (JOB/DM.X) */
void func_8009DF50(void) {
    s32 res[2];
    s32 k;

    if (D_8008A950.unk2 != 0) {
        D_8008A950.unk2 = 0;
    }
    res[0] = func_800149F4(0xC);
    res[1] = func_800149F4(0xC);
    if (res[0] == res[1]) {
        res[1] = res[0] + 1;
        if (res[1] >= 0xC) {
            res[1] = 0;
        }
    }

    D_80084350[0].unk39C = D_800AFD90[res[0]].unk0;
    D_80084350[0].unk39E = D_800AFD90[res[0]].unk1;
    D_80084350[0].unk322 = D_800AFD90[res[0]].unk2;
    k = D_800AFD90[res[0]].unk3;
    D_80084350[0].unk35A = D_800AFDC0[k].unk0[0] + func_800149F4(0xB);
    D_80084350[0].unk366 = D_800AFDC0[k].unk0[1] + func_800149F4(0xB);
    D_80084350[0].unk380 = D_800AFDC0[k].unk0[2];
    D_80084350[0].unk384 = D_800AFDC0[k].unk0[3] + func_800149F4(9);
    D_80084350[0].unk382 = D_800AFDC0[k].unk0[4] + func_800149F4(9);
    D_80084350[0].unk38F = (D_800AFDC0[k].unk0[5] + func_800149F4(D_800AFDC0[k].unk0[6])) * 2;
    D_80084350[0].unk395 = (D_800AFDC0[k].unk0[5] + func_800149F4(D_800AFDC0[k].unk0[6])) * 2;
    D_80084350[0].unk390 = D_800AA634[D_80084350[0].unk38F].unk0[2];
    D_80084350[0].unk392 = D_800AA634[D_80084350[0].unk38F].unk0[4];
    D_80084350[0].unk393 = k;
    D_80084350[0].unk394 = D_800AA634[D_80084350[0].unk38F].unk0[10];
    D_80084350[0].unk396 = D_800AAAF0[D_80084350[0].unk395].unk0[2];
    D_80084350[0].unk398 = D_800AAAF0[D_80084350[0].unk395].unk0[4];
    D_80084350[0].unk399 = k;
    D_80084350[0].unk39A = D_800AAAF0[D_80084350[0].unk395].unk0[10];

    D_80084350[1].unk39C = D_800AFD90[res[1]].unk0;
    D_80084350[1].unk39E = D_800AFD90[res[1]].unk1;
    D_80084350[1].unk322 = D_800AFD90[res[1]].unk2;
    k = D_800AFD90[res[1]].unk3;
    D_80084350[1].unk35A = D_800AFDC0[k].unk0[0] + func_800149F4(0xB);
    D_80084350[1].unk366 = D_800AFDC0[k].unk0[1] + func_800149F4(0xB);
    D_80084350[1].unk380 = D_800AFDC0[k].unk0[2];
    D_80084350[1].unk384 = D_800AFDC0[k].unk0[3] + func_800149F4(9);
    D_80084350[1].unk382 = D_800AFDC0[k].unk0[4] + func_800149F4(9);
    D_80084350[1].unk38F = (D_800AFDC0[k].unk0[5] + func_800149F4(D_800AFDC0[k].unk0[6])) * 2;
    D_80084350[1].unk395 = (D_800AFDC0[k].unk0[5] + func_800149F4(D_800AFDC0[k].unk0[6])) * 2;
    D_80084350[1].unk390 = D_800AA634[D_80084350[0].unk38F].unk0[2];
    D_80084350[1].unk392 = D_800AA634[D_80084350[0].unk38F].unk0[4];
    D_80084350[1].unk393 = k;
    D_80084350[1].unk394 = D_800AA634[D_80084350[0].unk38F].unk0[10];
    D_80084350[1].unk396 = D_800AAAF0[D_80084350[0].unk395].unk0[2];
    D_80084350[1].unk398 = D_800AAAF0[D_80084350[0].unk395].unk0[4];
    D_80084350[1].unk399 = k;
    D_80084350[1].unk39A = D_800AAAF0[D_80084350[0].unk395].unk0[10];

    D_80084340.unk0 = 1;
    D_80084340.unk2 = 3;
    D_80084340.unk6 = D_800AFD8C[func_800149F4(3)];
    D_80084340.unk4 = 0;
    D_80084340.unk8 = 0;
    D_80084340.unkA = 0;
    D_8008A998[0] = 0;
    D_8008A998[1] = 0;
    D_8008A998[5] = 0;
    D_8008A998[2] = 4;
    D_8008A998[3] = 4;
    D_8008A998[6] = 0;
    D_8008A998[8] = 0;
    D_8008A998[7] = 0;
    D_8008A998[9] = 0;
    D_8008A998[10] = 0;
    D_8008A998[11] = 0;
    D_8008A998[12] = 0;
    *(s32 *)&D_8008A950 = 0x10004;
}

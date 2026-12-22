#include "common.h"

void Snd_StopXa();
void Pad_OpenPauseMenu(s32 arg0);
void OptMenu_Run(s32 arg0, s32 arg1, s32 arg2);
void Snd_ResumeXa();

extern s32 gBattlePhase;
extern s32 gBattleFlags;
extern s16 D_80084342;
extern s32 gBattlePausedPhase;
extern s32 D_8008D65C;
extern s32 gOptMenuResult;

#ifdef VERSION_JP
extern u8 gOptions[];
extern s32 D_800EE0E8[];

/* JP 0x800BCB08 (US 0x800BE954). The JP body is mostly different: JP
   copies four bytes of gOptions into D_800EE0E8, sets flags of
   gBattleFlags from them, and has no early return. gOptMenuResult = 0 is in
   both branches: one store after them gives a new `lui`. */
void Battle_PauseMenu(void) {
    s32 flag = 1;
    s32 mode = 3;
    u32 a;

    if (D_80084342 == 2) {
        mode = 4;
    }
    if (gBattlePhase < 0) {
        flag = 0x80000001;
        gBattlePhase &= 0x7FFFFFFF;
        gBattleFlags &= ~1;
        gBattleFlags &= ~2;
        Snd_StopXa();
    }
    OptMenu_Run(flag, mode, 0);
    a = gOptions[0];
    D_800EE0E8[0] = a & 1;
    D_800EE0E8[1] = (a >> 4) & 1;
    D_800EE0E8[2] = gOptions[1];
    D_800EE0E8[3] = gOptions[2];
    D_800EE0E8[4] = gOptions[3];
    gBattleFlags &= 0xFF7FDF87;
    if (D_800EE0E8[0] == 1) {
        gBattleFlags |= 0x20;
    }
    if (D_800EE0E8[1] == 1) {
        gBattleFlags |= 0x40;
    }
    if (D_800EE0E8[3] > 0) {
        gBattleFlags |= 8;
    }
    if (D_800EE0E8[3] > 1) {
        gBattleFlags |= 0x10;
    }
    if (D_800EE0E8[3] > 2) {
        gBattleFlags |= 0x2000;
    }
    if (D_800EE0E8[4] == 1) {
        gBattleFlags |= 0x800000;
    }
    if (gOptMenuResult != 0) {
        gBattleFlags |= 3;
        if (gOptMenuResult != 4) {
            Snd_ResumeXa();
        }
        if (gOptMenuResult == 1 || gOptMenuResult == 4) {
            gBattlePhase = 3;
            gOptMenuResult = 0;
        } else {
            gBattlePhase = 0x80000006;
            gBattleFlags &= ~0x4000;
            if (gOptMenuResult == 3) {
                gBattleFlags |= 0x4000;
            }
            gOptMenuResult = 0;
        }
    }
}
#else
/* US 0x800BE954. Retail keeps the store of t, and a plain store is deleted
   as dead (the next store goes to the same address). The volatile store
   keeps it. */
void Battle_PauseMenu(void) {
    s32 flag = 1;
    s32 t;

    if (gBattlePhase < 0) {
        flag = 0x80000001;
        gBattlePhase &= 0x7FFFFFFF;
        gBattleFlags &= ~1;
        gBattleFlags &= ~2;
        if (D_80084342 != 0) {
            Snd_StopXa();
        }
    }
    if (D_80084342 == 0) {
        Pad_OpenPauseMenu(0);
        gBattlePausedPhase = 3;
        gBattlePhase = 0x80000008;
        return;
    }
    OptMenu_Run(flag, D_8008D65C, 0);
    if (gOptMenuResult == 1) {
        gBattlePhase = 3;
        gOptMenuResult = 0;
        gBattleFlags |= 3;
        Snd_ResumeXa();
    } else if (gOptMenuResult > 0) {
        if (gOptMenuResult < 4) {
            gBattlePhase = 0x80000006;
            t = gBattleFlags | 3;
            *(volatile s32 *)&gBattleFlags = t;
            gBattleFlags = t & ~0x4000;
            if (gOptMenuResult == 3) {
                gBattleFlags |= 0x4000;
            }
            gOptMenuResult = 0;
        }
    }
}
#endif

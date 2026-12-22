#include "common.h"

void Snd_UpdateXa(void);
s32 func_80049D70(void);
void Battle_PlaySeRequests(void);
void Battle_UpdateDemo(void);
void Fighter_DrawBoth(void);
void Battle_ClipFloorToHorizon(void);
void Cam_Update(void);
void Cam_StepOrbit(void);
void Fighter_StepAnims(void);
void Hud_Draw(void);
void Battle_DrawArena(void);
void Fx_RunSequences(void);
void Fx_UpdateScreenFlash(void);
void Battle_UpdateVibration(void);

extern s32 gPadPaused;
extern s16 gBattleSetup[];
extern s32 D_800884A4;
extern s16 D_8008A782;
extern s32 gPadPressed;
extern void (*gBattlePhaseFuncs[])(void);
extern s32 gFlashStep;
extern s32 gBattleFlags;
extern void (*D_800EF0EC)(void);
extern s32 gSeRequest[];
extern s32 gBattlePhase;
extern s32 gBattlePadPressed;
extern s32 gBattlePausedPhase;
extern s32 D_800FBA30;

/* US 0x800B9644. The volatile store keeps a store that retail has and that
   GCC deletes as dead. `*(T + i)`, not `T[i]`: the `T[i]` form loads the
   table address first. */
void func_800B9644(void) {
#ifndef VERSION_JP
    s32 a;
    s32 b;
    s32 t;
    s32 c;
#endif

    gSeRequest[0] = -1;
    gSeRequest[1] = -1;
    if (gBattleSetup[0] != 0) {
        gBattleSetup[0] = 0;
        D_8008A782 = 0;
        gBattlePhase = 0x80000000;
    }
#ifndef VERSION_JP
    c = gPadPressed;
    gBattlePadPressed = c;
    switch (gBattleSetup[1]) {
    case 0:
    case 1:
        gBattlePadPressed = c & 0xFFFF;
        break;
    case 3:
        gBattlePadPressed = 0;
        break;
    }
    if (gPadPaused != 0) {
        if (gBattlePausedPhase == -1) {
            a = gBattlePhase;
            gBattlePhase = 0x80000008;
            b = gFlashStep;
            gFlashStep = 0;
            t = gBattleFlags | 0x100000;
            *(volatile s32 *)&gBattleFlags = t;
            t &= ~1;
            t &= ~2;
            gBattleFlags = t;
            gBattlePausedPhase = a;
            D_800FBA30 = b;
        }
    } else {
        c = gBattlePausedPhase;
        if (c != -1) {
            gBattlePhase = c;
            gBattlePausedPhase = -1;
            gBattleFlags &= ~0x100000;
            if ((u16)c != 7) {
                gBattleFlags |= 3;
                gFlashStep = D_800FBA30;
            }
        }
    }
#endif
    D_800EF0EC = *(gBattlePhaseFuncs + gBattlePhase);
    D_800EF0EC();
    if (gBattleFlags & 0x10000) {
        Hud_Draw();
        Fighter_StepAnims();
        Battle_ClipFloorToHorizon();
        if (D_800884A4 != 0) {
            if (gBattleFlags & 0x02000000) {
                Battle_DrawArena();
            }
            Fx_UpdateScreenFlash();
        }
#ifndef VERSION_JP
        if (!(gBattleFlags & 0x100000))
#endif
        {
            Fx_RunSequences();
            Cam_StepOrbit();
            Cam_Update();
            Battle_UpdateVibration();
        }
        Fighter_DrawBoth();
        Battle_PlaySeRequests();
        if (gBattleFlags & 0x01000000) {
            Battle_UpdateDemo();
        }
    }
    func_80049D70();
    Snd_UpdateXa();
}

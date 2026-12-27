#include "vs.h"
#include "smooth.h"

void Snd_UpdateXa(void);
s32 rand(void);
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

/* US 0x800B9644. The volatile store keeps a store that retail has and that
   GCC deletes as dead. `*(T + i)`, not `T[i]`: the `T[i]` form loads the
   table address first. */
void Battle_RunFrame(void) {
#ifndef VERSION_JP
    s32 a;
    s32 b;
    s32 t;
    s32 c;
#endif

    gSeRequest[0] = -1;
    gSeRequest[1] = -1;
    if (gBattleSetup.unk0 != 0) {
        gBattleSetup.unk0 = 0;
        gMode.s.unk2 = 0;
        gBattlePhase = 0x80000000;
    }
#ifndef VERSION_JP
    c = gPadPressed;
    gBattlePadPressed = c;
    switch (gBattleSetup.unk2) {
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
            gPausedFlashStep = b;
        }
    } else {
        c = gBattlePausedPhase;
        if (c != -1) {
            gBattlePhase = c;
            gBattlePausedPhase = -1;
            gBattleFlags &= ~0x100000;
            if ((u16)c != 7) {
                gBattleFlags |= 3;
                gFlashStep = gPausedFlashStep;
            }
        }
    }
#endif
    /* Bit 31 of the phase means "first time". The PS1 address has 32 bits, so the bit
       goes away in the product. The cast does the same on a 64-bit host. */
    gCurPhaseFunc = *(void (**)(void))((u8 *)gBattlePhaseFuncs + (u32)(gBattlePhase * sizeof(gBattlePhaseFuncs[0])));
    gCurPhaseFunc();
    if (gBattleFlags & 0x10000) {
        SMOOTH_FRAME(gNormalSpeed != 0);
        Hud_Draw();
        Fighter_StepAnims();
        SMOOTH_ARENA(Battle_ClipFloorToHorizon);
        if (gNormalSpeed != 0) {
            if (gBattleFlags & 0x02000000) {
                SMOOTH_ARENA(Battle_DrawArena);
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
    rand();
    Snd_UpdateXa();
}

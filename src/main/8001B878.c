#include "common.h"
#include "exe.h"

/* One source file of the game: the modes that the main loop runs. The
 * functions are in the order of the source file, which is the order on JP. On
 * US, -O3 puts the small functions at the end, in the order of their first
 * declaration: that is the order of the prototypes below (docs/exe-files.md).
 * Do not change either order. */

void DmMode_Run(void);
void DmMode_LoadBattle(void);
void DmMode_RunBattle(void);
void StoryMode_LoadFirstBattle(void);
void StoryMode_RunFirstBattle(void);
void StoryMode_EnterTown(void);
void StoryMode_LoadBattle(void);
void StoryMode_RunBattle(void);
void VmMode_Start(void);
void VmMode_LoadBattle(void);
void VmMode_RunBattle(void);
void CmMode_Start(void);
void CmMode_LoadBattle(void);
void CmMode_RunBattle(void);
void Mode_Start(void);
void StoryMode_Run(void);
void VmMode_Run(void);
void CmMode_Run(void);
void TmMode_Run(void);
void Mode_Unused(void);

void Battle_RunFrame(void) IN_IMAGE(vs);
void Gfx_InitView(void);
s32 Load_Vs(void);

/* The button mask: JP tests one button less. */
#ifdef VERSION_JP
#define BUTTONS 0x800
#else
#define BUTTONS 0x840
#endif

/* US 0x8001BDA4 */
void Mode_Start(void) {
    gAttractSkip.attractSkip = 0;
    gAttractSkip.returnToTitleMenu = 0;
    gMode.w = 0x10001;
}

/* US 0x8001B878 */
void DmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gAttractToggle = 0;
        gDmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    gDmModeFunc = gDmModeFuncs[gDmModeState.s.unk0];
    gDmModeFunc();
    if (gDmModeState.s.unk0 >= 2 && gDmModeState.s.unk0 < 6 && (gPadPressed & BUTTONS)) {
        gAttractSkip.attractSkip = 1;
    }
    if (gAttractSkip.attractSkip != 0 && gDmModeState.s.unk0 == 2) {
        gDmModeState.w = 0x10006;
    }
}

/* US 0x8001B948 */
void DmMode_LoadBattle(void) {
    if (gDmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gDmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gDmModeState.w = 0x10005;
    }
}

/* US 0x8001B9A0 */
void DmMode_RunBattle(void) {
    if (gDmModeState.s.unk2 != 0) {
        gDmModeState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gAttractSkip.attractSkip = 1;
        gDmModeState.w = 0x10000;
        Gfx_InitView();
        gNowLoading = 1;
    }
}

/* US 0x8001BDC8 */
void StoryMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gStoryState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    gStoryModeFunc = gStoryModeFuncs[gStoryState.s.unk0];
    gStoryModeFunc();
}

/* US 0x8001BA18 */
void StoryMode_LoadFirstBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gStoryState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gStoryState.w = 0x10003;
    }
}

/* US 0x8001BA70 */
void StoryMode_RunFirstBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gStoryState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gStoryState.w = 0x10004;
        Gfx_InitView();
    }
}

/* US 0x8001BAFC */
void StoryMode_LoadBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gStoryState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gStoryState.w = 0x1000A;
    }
}

/* US 0x8001BB54 */
void StoryMode_RunBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gStoryState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gStoryState.w = 0x10007;
        Gfx_InitView();
        gNowLoading = 1;
    }
}

/* US 0x8001BAD0 */
void StoryMode_EnterTown(void) {
    WIDE_SCENE();
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gStoryState.w = 0x10007;
}

/* US 0x8001BE2C */
void VmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gVmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    gVmModeFunc = gVmModeFuncs[gVmModeState.s.unk0];
    gVmModeFunc();
}

/* US 0x8001BBF0 */
void VmMode_LoadBattle(void) {
    if (gVmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gVmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gVmModeState.w = 0x10004;
    }
}

/* US 0x8001BC48 */
void VmMode_RunBattle(void) {
    if (gVmModeState.s.unk2 != 0) {
        gVmModeState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        Gfx_InitView();
        gNowLoading = 1;
        gVmModeState.w = 0x10001;
    }
}

/* US 0x8001BBC0 */
void VmMode_Start(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gVmModeState.w = 0x10001;
    gNowLoading = 1;
}

/* US 0x8001BE90 */
void CmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gCmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    gCmModeFunc = gCmModeFuncs[gCmModeState.s.unk0];
    gCmModeFunc();
}

/* US 0x8001BCE0 */
void CmMode_LoadBattle(void) {
    if (gCmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gCmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gCmModeState.w = 0x10004;
    }
}

/* US 0x8001BD38 */
void CmMode_RunBattle(void) {
    if (gCmModeState.s.unk2 != 0) {
        gCmModeState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gCmModeState.w = 0x10001;
        Gfx_InitView();
        gNowLoading = 1;
    }
}

/* US 0x8001BCBC */
void CmMode_Start(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gCmModeState.w = 0x10001;
}

/* US 0x8001BEF4 */
void TmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gTmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    gTmModeFunc = gTmModeFuncs[gTmModeState.s.unk0];
    gTmModeFunc();
}

/* US 0x8001BF58 */
void Mode_Unused(void) {
    if (gMode.s.unk2 != 0) {
        gMode.s.unk2 = 0;
    }
}

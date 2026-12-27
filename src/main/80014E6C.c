#include "common.h"
#include "exe.h"

/* One source file of the game: the modes that load the overlays. The functions
 * are in the order of the source file, which is the order on JP. On US, -O3
 * puts the small functions at the end, in the order of their first
 * declaration: that is the order of the prototypes below (docs/exe-files.md).
 * Do not change either order. */

void Load_O1(void);
void Load_Dm(void);
void Mode_InitSound(void);
void Load_Sm(void);
void Load_Vm(void);
void Load_Cm(void);
void Load_Tm(void);
s32 Load_Vs(void);

void File_Load(u8 *name, u8 *dest);
s32 File_ReadSync(s32 arg0);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void Sprite_Set(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy);

void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void SsSetMVol(s32 arg0, s32 arg1);
void SsUtReverbOn(void);
void SsUtSetReverbDepth(s32 arg0, s32 arg1);
void SsUtSetReverbType(s32 arg0);
void printf(u8 *fmt, ...);

/* US 0x80015068 */
void Mode_InitSound(void) {
    if (gMode.s.unk2 != 0) {
        SsUtSetReverbType(5);
        SsUtReverbOn();
        gMode.s.unk2 = 0;
    }
    Snd_LoadSeBank(0, 0);
    SsSetMVol(0x7F, 0x7F);
    SsUtSetReverbDepth(0x3C, 0x3C);
    gMode.w = 0x10002;
}

/* US 0x80014FE8 */
void Load_Dm(void) {
    if (gDmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 0; /* JP does not set this. */
#endif
        File_Load(gDmFile, PS1_ADDR(gOverlayBase));
        gDmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gDmModeState.w = 0x10001;
    }
}

/* US 0x80014E6C */
void Load_O1(void) {
    s32 i;

    WIDE_KEPT_SCENE();
    if (gStoryState.s.unk2 != 0) {
        Sprite_Set(8, 2, 0x1C0, 0, 0x02000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        Sprite_Set(9, 2, 0x2C0, 0, 0x02000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this flag. */
#endif
        File_Load(gO1File, PS1_ADDR(gOverlayBase));
        gStoryState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gStoryState.w = 0x10005;
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
    }
}

/* US 0x800150E8 */
void Load_Sm(void) {
    WIDE_SCENE();
    if (gStoryState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this. */
#endif
        File_Load(gSmFile, PS1_ADDR(gOverlayBase));
        gStoryState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gStoryState.w = 0x10008;
        printf(gSmLoadedDebugFormat, gMode.w, 0x10008);
    }
}

/* US 0x80015188 */
void Load_Vm(void) {
    if (gVmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 2; /* JP does not set this. */
#endif
        File_Load(gVmFile, PS1_ADDR(gOverlayBase));
        gVmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gVmModeState.w = 0x10002;
    }
}

/* US 0x8001520C */
void Load_Cm(void) {
    if (gCmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 3; /* JP does not set this. */
#endif
        File_Load(gCmFile, PS1_ADDR(gOverlayBase));
        gCmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gCmModeState.w = 0x10002;
    }
}

/* US 0x80015290 */
void Load_Tm(void) {
    if (gTmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 4; /* JP does not set this. */
#endif
        File_Load(gTmFile, PS1_ADDR(gOverlayBase));
        gTmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gTmModeState.w = 0x10001;
    }
}

/* US 0x80015314 */
s32 Load_Vs(void) {
    s32 ok = 0;

    if (gVsLoadPending != 0) {
        if (File_ReadSync(1) != 0) {
            return ok;
        }
        File_Load(gVsFile, PS1_ADDR(gOverlayBase));
        gVsLoadPending = 0;
    }
    if (File_ReadSync(1) == 0) {
        ok = 1;
    }
    return ok;
}

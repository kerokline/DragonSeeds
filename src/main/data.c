/* The data of the boot exe: US 0x8005186C-0x800523A0, JP 0x8004FD88-0x8005083C,
   and the strings at the start of the image. The data after it belongs to the
   PsyQ library and stays asm. The other strings and tables of .rodata are in
   the data_*.c files, because C jump tables are between them. The values come
   from the disc (docs/native-data.md). The order of the objects is their order
   in the image. */
#include "common.h"
#include "exe.h"
#include "overlay_funcs.h"

#define DISC_DATA "main/data.h"
#include "disc_data.h"

DISC_CONST u8 gBootPicturesFile[10] DISC_INIT(gBootPicturesFile, FILES);
#ifdef VERSION_US
/* No C reads it. */
DISC_CONST u8 D_8001000C[10] DISC_INIT(D_8001000C, STRING);
#endif
DISC_CONST u8 gHostProbePath[17] DISC_INIT(gHostProbePath, FILES);
DISC_CONST u8 gCdFileTableFile[11] DISC_INIT(gCdFileTableFile, FILES);
DISC_CONST u8 gCdTocErrorDebugText[41] DISC_INIT(gCdTocErrorDebugText, STRING);

void (*gModeFuncs[8])(void) DISC_INIT(gModeFuncs, FUNCTIONS);
u8 gBiobankLastCell DISC_INIT(gBiobankLastCell, STATE);
#ifdef VERSION_US
PanelRect gPauseItemRects[4] DISC_INIT(gPauseItemRects, LAYOUT);
PanelRect gPauseConfirmRects[6] DISC_INIT(gPauseConfirmRects, LAYOUT);
#endif
u8 gPadActAlign[6] DISC_INIT(gPadActAlign, INPUT);
ScreenSize gScreenSizes[10] DISC_INIT(gScreenSizes, LAYOUT);
u8 *gHostProbeFile DISC_INIT(gHostProbeFile, STATE);
s32 gHostPresent DISC_INIT(gHostPresent, STATE);
s32 gLoadFromCd DISC_INIT(gLoadFromCd, STATE);
s32 gCdReadPending DISC_INIT(gCdReadPending, STATE);
u8 gCdReadMode[4] DISC_INIT(gCdReadMode, FILES);
/* No C reads it. */
u8 *D_8005194C[2] DISC_INIT(D_8005194C, STRING);
IntPair gSeTones[73] DISC_INIT(gSeTones, SOUND);
u8 *gSeBankFiles[51][2] DISC_INIT(gSeBankFiles, FILES);
u8 *gBgmFiles[12] DISC_INIT(gBgmFiles, FILES);
char *gXaFiles[4] DISC_INIT(gXaFiles, FILES);
s32 gXaLengths[4][16] DISC_INIT(gXaLengths, SOUND);
u8 *PS1_FIXED gSeBankHeads[4] DISC_INIT(gSeBankHeads, MEMORY);
u8 *PS1_FIXED gSeBankBodies[4] DISC_INIT(gSeBankBodies, MEMORY);
s32 gSeBankVabIds[16] DISC_INIT(gSeBankVabIds, SOUND);
TimHeader gScreenshotHeader DISC_INIT(gScreenshotHeader, SPRITE);
s32 gScreenshotCount DISC_INIT(gScreenshotCount, STATE);
ModelAnimList *PS1_FIXED gModelMotions[2] DISC_INIT(gModelMotions, MEMORY);
u32 *PS1_FIXED gModelMeshes[2] DISC_INIT(gModelMeshes, MEMORY);
u8 *PS1_FIXED D_80051EFC[2] DISC_INIT(D_80051EFC, MEMORY);
u32 *PS1_FIXED gWeaponMeshes[4] DISC_INIT(gWeaponMeshes, MEMORY);
u32 *PS1_FIXED gReflectorMeshes[2] DISC_INIT(gReflectorMeshes, MEMORY);
u8 *gDragonFiles[20][11] DISC_INIT(gDragonFiles, FILES);
s16 gChoiceTextUv[4][4] DISC_INIT(gChoiceTextUv, SPRITE);
BoxFrame gChoiceBoxFrames[9] DISC_INIT(gChoiceBoxFrames, ANIMATION);
void (*gDmModeFuncs[14])(void) DISC_INIT(gDmModeFuncs, FUNCTIONS);
void (*gStoryModeFuncs[11])(void) DISC_INIT(gStoryModeFuncs, FUNCTIONS);
void (*gVmModeFuncs[5])(void) DISC_INIT(gVmModeFuncs, FUNCTIONS);
void (*gCmModeFuncs[5])(void) DISC_INIT(gCmModeFuncs, FUNCTIONS);
void (*gTmModeFuncs[2])(void) DISC_INIT(gTmModeFuncs, FUNCTIONS);
void (*gOptMenuPageFuncs[OPT_MENU_PAGES])(void) DISC_INIT(gOptMenuPageFuncs, FUNCTIONS);

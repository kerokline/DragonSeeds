/* The strings of the overlay loaders and of the file code of the boot exe:
   US 0x800100A0-0x80010152, JP 0x80010058-0x800100EA. The values come from the
   disc (docs/native-data.md). */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_load.h"
#include "disc_data.h"

#ifdef VERSION_US
DISC_CONST u8 gPauseEndDebugText[13] DISC_INIT(gPauseEndDebugText, STRING);
DISC_CONST u8 gPauseStartDebugText[13] DISC_INIT(gPauseStartDebugText, STRING);
#endif
DISC_CONST u8 gDmFile[9] DISC_INIT(gDmFile, FILES);
DISC_CONST u8 gO1File[9] DISC_INIT(gO1File, FILES);
DISC_CONST u8 gSmFile[9] DISC_INIT(gSmFile, FILES);
DISC_CONST u8 gSmLoadedDebugFormat[13] DISC_INIT(gSmLoadedDebugFormat, STRING);
DISC_CONST u8 gVmFile[9] DISC_INIT(gVmFile, FILES);
DISC_CONST u8 gCmFile[9] DISC_INIT(gCmFile, FILES);
DISC_CONST u8 gTmFile[9] DISC_INIT(gTmFile, FILES);
DISC_CONST u8 gVsFile[9] DISC_INIT(gVsFile, FILES);
DISC_CONST u8 gDeviceSeparator[2] DISC_INIT(gDeviceSeparator, STRING);
DISC_CONST u8 gCdVersionMark[2] DISC_INIT(gCdVersionMark, STRING);
DISC_CONST u8 gCdVersionSuffix[3] DISC_INIT(gCdVersionSuffix, STRING);
DISC_CONST u8 gCdDeviceName[7] DISC_INIT(gCdDeviceName, STRING);
DISC_CONST u8 gHostDeviceName[5] DISC_INIT(gHostDeviceName, STRING);
/* The load address of the overlays. It stays a number: see exe.h. */
DISC_CONST s32 gOverlayBase DISC_INIT(gOverlayBase, MEMORY);
/* The two strings of D_8005194C. */
DISC_CONST u8 D_80010144[6] DISC_INIT(D_80010144, STRING);
DISC_CONST u8 D_8001014C[6] DISC_INIT(D_8001014C, STRING);

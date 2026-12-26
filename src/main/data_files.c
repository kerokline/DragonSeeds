/* The file names and the messages of the sound code and of the model code of the
   boot exe: US 0x80010394-0x800116CA, JP 0x8001032C-0x80011662. The values come
   from the disc (docs/native-data.md).

   The compiler wrote the strings of each name table together. So each table
   has one object here for all its names, and the table points into it. No C
   names a string of these four objects alone. */
#include "common.h"
#include "exe.h"

#define DISC_DATA "main/data_files.h"
#include "disc_data.h"

DISC_CONST u8 gSeBankFileNames[1638] DISC_INIT(gSeBankFileNames, FILES);
DISC_CONST u8 gBgmFileNames[238] DISC_INIT(gBgmFileNames, FILES);
DISC_CONST char gXaFileNames[62] DISC_INIT(gXaFileNames, FILES);
DISC_CONST char gBgmLoadedDebugText[9] DISC_INIT(gBgmLoadedDebugText, STRING);
DISC_CONST char gBgmLoadDebugText[5] DISC_INIT(gBgmLoadDebugText, STRING);
DISC_CONST char gBgmHeadErrorDebugFormat[13] DISC_INIT(gBgmHeadErrorDebugFormat, STRING);
DISC_CONST char gBgmBodyErrorDebugText[13] DISC_INIT(gBgmBodyErrorDebugText, STRING);
DISC_CONST u8 gSeHeadErrorDebugText[11] DISC_INIT(gSeHeadErrorDebugText, STRING);
DISC_CONST u8 gSeBodyErrorDebugText[11] DISC_INIT(gSeBodyErrorDebugText, STRING);
DISC_CONST u8 gScreenshotNameFormat[24] DISC_INIT(gScreenshotNameFormat, FILES);
DISC_CONST u8 gScreenshotErrorDebugText[17] DISC_INIT(gScreenshotErrorDebugText, STRING);
DISC_CONST u8 gScreenshotDoneDebugFormat[13] DISC_INIT(gScreenshotDoneDebugFormat, STRING);
DISC_CONST u8 gMemClearDebugFormat[13] DISC_INIT(gMemClearDebugFormat, STRING);
DISC_CONST u8 gDragonFileNames[2797] DISC_INIT(gDragonFileNames, FILES);
DISC_CONST u8 gWeaponsFile[10] DISC_INIT(gWeaponsFile, FILES);
DISC_CONST u8 gReflectorsFile[10] DISC_INIT(gReflectorsFile, FILES);

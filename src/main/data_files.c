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

DISC_CONST u8 D_80010394[1638] DISC_INIT(D_80010394, FILES);
DISC_CONST u8 D_800109FC[238] DISC_INIT(D_800109FC, FILES);
DISC_CONST char D_80010AEC[62] DISC_INIT(D_80010AEC, FILES);
DISC_CONST char D_80010B2C[9] DISC_INIT(D_80010B2C, STRING);
DISC_CONST char D_80010B38[5] DISC_INIT(D_80010B38, STRING);
DISC_CONST char D_80010B40[13] DISC_INIT(D_80010B40, STRING);
DISC_CONST char D_80010B50[13] DISC_INIT(D_80010B50, STRING);
DISC_CONST u8 D_80010B60[11] DISC_INIT(D_80010B60, STRING);
DISC_CONST u8 D_80010B6C[11] DISC_INIT(D_80010B6C, STRING);
DISC_CONST u8 D_80010B78[24] DISC_INIT(D_80010B78, FILES);
DISC_CONST u8 D_80010B90[17] DISC_INIT(D_80010B90, STRING);
DISC_CONST u8 D_80010BA4[13] DISC_INIT(D_80010BA4, STRING);
DISC_CONST u8 D_80010BB4[13] DISC_INIT(D_80010BB4, STRING);
DISC_CONST u8 gDragonFileNames[2797] DISC_INIT(gDragonFileNames, FILES);
DISC_CONST u8 D_800116B4[10] DISC_INIT(D_800116B4, FILES);
DISC_CONST u8 D_800116C0[10] DISC_INIT(D_800116C0, FILES);

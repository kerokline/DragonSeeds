/* The characters of the name entry, and the first strings of JOB/SM.X:
   .rodata US 0x8009D718-0x8009D8BC, JP 0x8009BB38-0x8009BF5C. The values come
   from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_entry.h"
#include "disc_data.h"

/* The characters of the name entry: one Shift-JIS string for each cell.
   gNameCellChars points to them. The bytes are those of gNameChars of JOB/DM.X. */
DISC_CONST char gNameChars[NAME_CHARS_1][4] DISC_INIT(gNameChars, STRING);
/* The same. The first string is the blank that NameEntry_Update writes. */
DISC_CONST char gNameCharsBlank[NAME_CHARS_2][4] DISC_INIT(gNameCharsBlank, STRING);
DISC_CONST char gTownLoadDebugText[4] DISC_INIT(gTownLoadDebugText, STRING);
DISC_CONST char gTownPicturesFile[10] DISC_INIT(gTownPicturesFile, FILES);
DISC_CONST char gTownMapPicturesFile[12] DISC_INIT(gTownMapPicturesFile, FILES);
DISC_CONST char gTownMapGearDebugFormat[12] DISC_INIT(gTownMapGearDebugFormat, STRING);

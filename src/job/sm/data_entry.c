/* The characters of the name entry, and the first strings of JOB/SM.X:
   .rodata US 0x8009D718-0x8009D8BC, JP 0x8009BB38-0x8009BF5C. The values come
   from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_entry.h"
#include "disc_data.h"

/* The characters of the name entry: one Shift-JIS string for each cell.
   D_800DF5C0 points to them. The bytes are those of D_8009D718 of JOB/DM.X. */
DISC_CONST char D_8009D718[NAME_CHARS_1][4] DISC_INIT(D_8009D718, STRING);
/* The same. The first string is the blank that NameEntry_Update writes. */
DISC_CONST char D_8009D7E8[NAME_CHARS_2][4] DISC_INIT(D_8009D7E8, STRING);
DISC_CONST char D_8009D894[4] DISC_INIT(D_8009D894, STRING);
DISC_CONST char D_8009D898[10] DISC_INIT(D_8009D898, FILES);
DISC_CONST char D_8009D8A4[12] DISC_INIT(D_8009D8A4, FILES);
DISC_CONST char D_8009D8B0[12] DISC_INIT(D_8009D8B0, STRING);

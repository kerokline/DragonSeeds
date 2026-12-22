/* The strings of Card_RunSavePanel (JOB/VM.X): US 0x8009D934-0x8009D964,
   JP 0x8009BD4C-0x8009BD88. The values come from the disc
   (docs/native-data.md). */
#include "vm.h"

#define DISC_DATA "job/vm/data_save.h"
#include "disc_data.h"

DISC_CONST char D_8009D934[SAVE_TITLE_SIZE] DISC_INIT(D_8009D934, STRING);
#ifdef VERSION_JP
DISC_CONST char D_8009BD60_jp[19] DISC_INIT(D_8009BD60_jp, STRING);
#endif
DISC_CONST char D_8009D950[11] DISC_INIT(D_8009D950, STRING);
DISC_CONST char D_8009D95C[4] DISC_INIT(D_8009D95C, STRING);
DISC_CONST char D_8009D960[4] DISC_INIT(D_8009D960, STRING);

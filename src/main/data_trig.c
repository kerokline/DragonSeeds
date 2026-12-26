/* The sine table of LIBGTE: US 0x8005509C-0x8005909C, JP 0x800533F8-0x800573F8.
   It is library data, and it is in C because src/job/vs/8009FCE0.c reads it.
   The library data before it and after it stays asm. The values come from the
   disc (docs/native-data.md). */
#include "common.h"
#include "psyq.h"

#define DISC_DATA "main/data_trig.h"
#include "disc_data.h"

SinCos rcossin_tbl[4096] DISC_INIT(rcossin_tbl, LIBRARY);

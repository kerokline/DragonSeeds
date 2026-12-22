#include "common.h"
#include "exe.h"

/* A record of the exe. JP has shorter name fields, so its records are
   smaller. */
#ifdef VERSION_JP
#define REC_SIZE 0x72
#else
#define REC_SIZE 0x82
#endif

/* US 0x800BFCF8 */
void Dragon_ClearRecord(s32 arg0) {
    /* The bound is a local: cse cannot carry its value into the loop, so
       the loop keeps it in a register and is not reversed. */
    s32 n = REC_SIZE;
    s32 i;
    u8 *p = &gSave[0].unk320[arg0].unk0;

    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
}

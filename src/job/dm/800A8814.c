#include "common.h"
#include "ps1_addr.h"

void Mdec_Init(s32);
void Mdec_SetOutCallback(void (*)(void));
void StSetRing(void *, s32);
void StSetStream(s32, s32, s32, s32, s32);
void Movie_StartRead(void *);

/* US 0x800A8814 (JOB/DM.X) */
void Movie_InitStream(void *arg0, void (*arg1)(void)) {
    Mdec_Init(0);
    Mdec_SetOutCallback(arg1);
    StSetRing(PS1_ADDR(0x80185200), 0x20);
    StSetStream(1, 1, -1, 0, 0);
    Movie_StartRead(arg0);
}

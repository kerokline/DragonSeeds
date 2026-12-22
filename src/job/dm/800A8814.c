#include "common.h"

void Mdec_Init(s32);
void Mdec_SetOutCallback(s32);
void func_8002CA10(s32, s32);
void func_8002FE20(s32, s32, s32, s32, s32);
void Movie_StartRead(s32);

/* US 0x800A8814 (JOB/DM.X) */
void Movie_InitStream(s32 arg0, s32 arg1) {
    Mdec_Init(0);
    Mdec_SetOutCallback(arg1);
    func_8002CA10(0x80185200, 0x20);
    func_8002FE20(1, 1, -1, 0, 0);
    Movie_StartRead(arg0);
}

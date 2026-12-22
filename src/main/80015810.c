#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad[13];
} Ch16;

s32 func_8004E54C(s32 arg0, s32 arg1, s32 arg2);
extern Ch16 D_8008AA58[];

/* US 0x80015810 */
void Pad_SetVibration(s32 ch, s32 mode, s32 val) {
    if (func_8004E54C(ch * 16, 2, 0) != 0) {
        if (mode == 0) {
            D_8008AA58[ch].unk1 = val;
        }
        if (mode == 1) {
            D_8008AA58[ch].unk2 = val;
        }
    } else if (mode == 0) {
        D_8008AA58[ch].unk1 = 0x40;
        D_8008AA58[ch].unk2 = val;
    }
}

#include "common.h"
#include "exe.h"

s32 PadInfoMode(s32 arg0, s32 arg1, s32 arg2);

/* US 0x80015810 */
void Pad_SetVibration(s32 ch, s32 mode, s32 val) {
    if (PadInfoMode(ch * 16, 2, 0) != 0) {
        if (mode == 0) {
            D_8008AA58[ch].e[0].b[1] = val;
        }
        if (mode == 1) {
            D_8008AA58[ch].e[0].b[2] = val;
        }
    } else if (mode == 0) {
        D_8008AA58[ch].e[0].b[1] = 0x40;
        D_8008AA58[ch].e[0].b[2] = val;
    }
}

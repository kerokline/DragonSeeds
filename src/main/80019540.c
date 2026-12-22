#include "common.h"

void func_80025360(s32 a, s32 b);
void func_800253A0(s32 a, s32 b, u16 l, u16 r);
extern u8 gSoundOptions[];
extern s32 D_80051954[2];

static inline void PlayCursor(void) {
    u16 vol = gSoundOptions[2] * 36 / 127;

    func_80025360(D_80051954[0], D_80051954[1]);
    func_800253A0(D_80051954[0], D_80051954[1], vol, vol);
}

/* US 0x80019540 */
void Menu_MoveListCursor(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top) {
    s32 v[2];
    s32 rest;

    v[0] = *cursor;
    v[1] = *top;
    if (pad & 0x1000) {
        if (v[0] > 0) {
            PlayCursor();
            v[0]--;
        } else if (v[1] > 0) {
            PlayCursor();
            v[1]--;
        }
    } else if (pad & 0x4000) {
        rest = total - v[1];
        if (win >= rest) {
            if (v[0] < rest - 1) {
                PlayCursor();
                v[0]++;
            }
        } else if (v[0] < win - 1) {
            PlayCursor();
            v[0]++;
        } else {
            PlayCursor();
            v[1]++;
        }
    }
    *cursor = v[0];
    *top = v[1];
}

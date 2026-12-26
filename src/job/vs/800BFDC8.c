#include "vs.h"

void Snd_PlaySe(s32 arg0);

/* US 0x800BFDC8 */
void Battle_PlaySeRequests(void) {
    s32 i;

    if (gSeRequest[0] != -1 && gSeRequest[1] != -1 &&
        gSeRequest[0] - 0x1C == gSeRequest[1] - 0x30) {
        if (gSeRequest[0] < 0x2D ||
            (gFighterStats[0].unk38 == gFighterStats[1].unk38 &&
             gFormSoundClasses[gFighterStats[0].unk3C] == gFormSoundClasses[gFighterStats[1].unk3C])) {
            gSeRequest[1] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (gSeRequest[i] != -1) {
            Snd_PlaySe(gSeRequest[i]);
        }
    }
}

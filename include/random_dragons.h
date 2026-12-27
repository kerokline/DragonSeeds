#ifndef RANDOM_DRAGONS_H
#define RANDOM_DRAGONS_H
/*
 * The rule "random-dragons" (rules.h): the three wild dragons of the forest, and each team of the
 * team battle, when the card has no save of another game. Include it after sm.h or cm.h.
 *
 * On the PS1, the saves of other games on the card select these dragons (docs/forest.md). A save
 * of another game still does that with the rule. The PS1 build has none of this code.
 */
#include "rules.h"

#ifndef PSX
enum {
    USUAL_DRAGONS = 0x1B0, /* rows 0 to 431 of the list */
    SPECIAL_DRAGONS = 32   /* the rows after them, one for each product number of the game's list */
};

s32 Rng_Range(s32 arg0);

/* Two different usual dragons, and a special one in the third place, where the game puts it. */
static inline void RandomDragons_Roll(s32 *ids) {
    ids[0] = Rng_Range(USUAL_DRAGONS);
    ids[1] = Rng_Range(USUAL_DRAGONS - 1);
    if (ids[1] >= ids[0]) {
        ids[1]++;
    }
    ids[2] = USUAL_DRAGONS + Rng_Range(SPECIAL_DRAGONS);
}

/* Is there a save of another game on the card? The digits of the product code start at byte 7. */
static inline s32 RandomDragons_HasOtherGame(s32 port, s32 cardState) {
#ifdef VERSION_JP
    static const char own[] = "01514";
#else
    static const char own[] = "00734";
#endif
    s32 i;
    s32 n;

    if (cardState != 1) {
        return 0;
    }
    for (i = 0; i < gCardPort[port].unk18; i++) {
        for (n = 0; n < 5; n++) {
            if (gCardDir[port][i].unk0[n + 7] != own[n]) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

#endif

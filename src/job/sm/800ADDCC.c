#include "sm.h"

s32 Rng_Range(s32);
void printf(char *);

/* US 0x800ADDCC, JP 0x800AC078 */
void Wager_PickOpponents(void) {
    s32 mask = 0;
    s32 j;
    s32 k;
    s32 r;

    for (j = 0; j < 3; j++) {
        gWagerOpponents[j].b0 = Rng_Range(10);
        k = 0;
    retry:
        if (!((mask >> gWagerOpponents[j].b0) & 1)) {
            /* REFACTOR(weight): raises mask above j in global allocation */
            do {
                mask |= 1 << gWagerOpponents[j].b0;
            } while (0);
        } else {
            gWagerOpponents[j].b0++;
            if (gWagerOpponents[j].b0 >= 10) {
                gWagerOpponents[j].b0 = 0;
            }
            k++;
            if (k < 10) {
                goto retry;
            }
        }
        r = Rng_Range(gWagerStrengths[j][1]) + gWagerStrengths[j][0];
        gWagerOpponents[j].b1 = r;
        k = gWagerSpecies[gWagerOpponents[j].b0];
        r = gWagerSpeciesTypes[k][0];
        r = Rng_Range(r + 1);
        gWagerOpponents[j].b2 = gWagerSpeciesTypes[k][r + 1];
        gWagerOpponents[j].b3 = Rng_Range(2);
    }
    printf(gWagerPickedDebugText);
}

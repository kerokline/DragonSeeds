#include "sm.h"

s32 Rng_Range(s32);
void printf(char *);

/* US 0x800ADDCC */
void Wager_PickOpponents(void) {
    s32 mask = 0;
    s32 j = 0;
    s32 k;
#ifdef VERSION_JP
    u8 (*t2)[4] = gWagerSpeciesTypes;
#else
    /* REFACTOR(sptr): retail adds the address of each table as the second
       operand. No pointer form gives that order. */
    sptr t1 = (sptr)gWagerSpecies;
    sptr t2 = (sptr)gWagerSpeciesTypes;
#endif
    WagerOpponent *p = gWagerOpponents;
    u8 *q = gWagerStrengths[0];
    s32 r;

top:
    p->b0 = Rng_Range(10);
    k = 0;
loop:
    /* REFACTOR(weight): raises mask above j in global allocation */
    do {
        r = (mask >> p->b0) & 1;
    } while (0);
    if (!r) {
        mask |= 1 << p->b0;
        goto done;
    }
    p->b0++;
    if (p->b0 >= 10) {
        p->b0 = 0;
    }
    k++;
    if (k < 10) goto loop;
done:
    j++;
    r = Rng_Range(q[1]) + q[0];
    p->b1 = r;
#ifdef VERSION_JP
    /* JP loads gWagerSpecies each pass, and keeps the address of the row. */
    k = gWagerSpecies[p->b0];
    q += 2;
    r = t2[k][0];
    r = Rng_Range(r + 1);
    p->b2 = (t2[k] + r)[1];
#else
    k = *(u8 *)(p->b0 + t1);
    k *= 4;
    q += 2;
    r = *(u8 *)(k + t2);
    r = Rng_Range(r + 1);
    /* REFACTOR(weight): keeps k++ after the call in sched1 */
    do {
        k++;
    } while (0);
    p->b2 = *(u8 *)(r + k + t2);
#endif
    p->b3 = Rng_Range(2);
    p++;
    if (j < 3) goto top;
    printf(D_8009DCB0);
}

#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers (__floatsidf, __muldf3 and others).
 * The region map gives their US exe addresses.
 */

void Snd_PlaySe(s32 arg0);

#ifdef VERSION_JP
/* JP-only: five glyphs after the number. JP 0x800C52C4 reads it too, so
 * it is a shared object, not a local initializer. */
typedef struct {
    s16 v[5];
} Tail5;
extern Tail5 gJunkUnitTail;
#endif

/* US 0x800C8AEC */
void Item_RaiseStat(s16 *p, s16 a, s16 b) {
    float f;
    s16 n;
    s16 t;
    s16 q;
    u8 i;
#ifdef VERSION_JP
    /* JP writes the number into a text line, then a fixed tail of five
     * glyphs. The line slot moves with the record index (n / 5). */
    Tail5 tail = gJunkUnitTail;
#endif

    f = ((p[0] + p[0] * 0.01 + 1.0) * 0.04) * (a + b * 0.01);
    n = f;
    p[0] += n;
    p[1] += (s16)(f - n) * 100;
    if (p[0] >= 1000) {
        f = f - (p[0] - 999);
        p[0] = 999;
        p[1] = 99;
    }
    if (f >= 1.0f) {
        Snd_PlaySe(11);
    }
    t = f;
    q = t / 10;
#ifdef VERSION_JP
    if (q == 0) {
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[gJunkDayItems[gJunkItemCursor] / 5 + 3] = t + 0x21;
        for (i = gJunkDayItems[gJunkItemCursor] / 5 + 4; i < gJunkDayItems[gJunkItemCursor] / 5 + 9; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = tail.v[i - (gJunkDayItems[gJunkItemCursor] / 5 + 4)];
        }
        for (i = gJunkDayItems[gJunkItemCursor] / 5 + 9; i < 13; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
        }
    } else {
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[gJunkDayItems[gJunkItemCursor] / 5 + 3] = q + 0x21;
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[gJunkDayItems[gJunkItemCursor] / 5 + 4] = t - (s16)(f / 10.0f) * 10 + 0x21;
        for (i = gJunkDayItems[gJunkItemCursor] / 5 + 5; i < gJunkDayItems[gJunkItemCursor] / 5 + 10; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = tail.v[i - (gJunkDayItems[gJunkItemCursor] / 5 + 5)];
        }
        for (i = gJunkDayItems[gJunkItemCursor] / 5 + 10; i < 13; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
        }
    }
#else
    if (q == 0) {
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[0] = t + 0x5B6;
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] = 0x5B0;
        for (i = 2; i < 18; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
        }
    } else {
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[0] = q + 0x5B6;
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] = t - (s16)(f / 10.0f) * 10 + 0x5B6;
        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[2] = 0x5B0;
        for (i = 3; i < 18; i++) {
            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
        }
    }
#endif
}

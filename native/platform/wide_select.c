/* The ratios of the wide picture (wide_select.h). The settings use them with no game. */
#include <string.h>

#include "wide_select.h"

/* The picture has 240 lines and square pixels. Its width is even: 384, 426 and 560 columns. */
static const struct {
    const char *name;
    int columns; /* more than 320, at each side */
} sRatios[WIDE_RATIOS] = {
    [WIDE_4_3] = { "4:3", 0 },
    [WIDE_16_10] = { "16:10", 32 },
    [WIDE_16_9] = { "16:9", 53 },
    [WIDE_21_9] = { "21:9", 120 },
};

const char *Wide_Name(int ratio)
{
    return sRatios[ratio].name;
}

int Wide_FromName(const char *name)
{
    int i;

    for (i = 0; i < WIDE_RATIOS; i++) {
        if (strcmp(sRatios[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int Wide_RatioColumns(int ratio)
{
    return sRatios[ratio].columns;
}

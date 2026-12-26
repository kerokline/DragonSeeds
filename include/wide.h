#ifndef WIDE_H
#define WIDE_H
/*
 * The wide picture of the native build (docs/widescreen.md).
 *
 * The retail picture has 320 columns. The wide picture shows more columns at its left and at its
 * right side, and the 320 columns in its center do not change. The game C uses this header where
 * it drops or cuts a part at the two edges of the retail picture.
 *
 *   if (x < -0xA0 - WIDE_COLUMNS)          the left edge of the picture
 *   WIDE_DO(Wide_SortStrip(...);)          only with the wide picture
 *
 * PS1 build (PSX): WIDE_COLUMNS is 0, and WIDE_DO is nothing. So the retail code stays.
 *
 * Host build: the platform layer defines the two functions (native/platform/wide.c).
 */
#ifdef PSX
#define WIDE_COLUMNS 0
#define WIDE_DO(...)
#else
/* The columns at each side now. It is 0 if the picture is not wide. */
int Wide_Columns(void);

/*
 * Draw the two side parts of a background strip. The picture of the strip has 512 columns, in two
 * texture pages, and it repeats. PAGES is two POLY_FT4 that have the page and the clut of each
 * half. START is the column of the screen where the strip starts, from the center of the picture.
 * The lines TOP to BOTTOM of the screen show the lines V_TOP to V_BOTTOM of the texture. TABLE is
 * a GsOT.
 */
void Wide_SortStrip(const void *pages, int start, int top, int bottom, int vTop, int vBottom, void *table,
                    int priority);

#define WIDE_COLUMNS Wide_Columns()
/* The lines below the background, to the floor. With 21:9, the largest space that we measured has 4. */
#define WIDE_STRIP_MORE 16
#define WIDE_DO(...)               \
    do {                           \
        if (Wide_Columns() != 0) { \
            __VA_ARGS__            \
        }                          \
    } while (0)
#endif

#endif

/*
 * The wide picture (wide_select.h, and include/wide.h for the game C).
 */
#include <stddef.h>
#include <string.h>

#include "gpu.h"
#include "gs_state.h"
#include "overlay.h"
#include "wide.h"
#include "wide_select.h"

void Psx_GsSortPoly(void *polygon, GsOT *table, int priority);

#define PICTURE_HALF 160
#define PAGE_COLUMNS 256
#define STRIP_COLUMNS (2 * PAGE_COLUMNS)

/* The words of a POLY_FT4. */
#define POLYGON_WORDS 10
#define WORD_COLOR 1
#define WORD_PLACE 2   /* of the first corner. The next corner is 2 words after it. */
#define WORD_TEXTURE 3
#define COLOR_MASK 0xFF000000u
#define COLOR_PLAIN 0x808080u

static int sSelected;
static int sNow;

/* The battles are the overlay VS. */
static void OverlayChanged(const char *image)
{
    sNow = image != NULL && strcmp(image, "vs") == 0 ? sSelected : 0;
    Gpu_SetSides(sNow);
}

void Wide_Select(int ratio)
{
    sSelected = Wide_RatioColumns(ratio);
    Overlay_SetListener(OverlayChanged);
}

int Wide_PictureColumns(void)
{
    return sSelected;
}

int Wide_Columns(void)
{
    return sNow;
}

static void SortPart(const unsigned int *page, int left, int right, int u, const int y[2], const int v[2], GsOT *table,
                     int priority)
{
    unsigned int polygon[POLYGON_WORDS];
    /* The polygon does not have the column of its right edge, so U + the width is one texel for
       each column. The last column of a page has no next number. */
    int uEnd = u + right - left < PAGE_COLUMNS ? u + right - left : PAGE_COLUMNS - 1;
    int i;

    memcpy(polygon, page, sizeof(polygon));
    polygon[WORD_COLOR] = (polygon[WORD_COLOR] & COLOR_MASK) | COLOR_PLAIN;
    for (i = 0; i < 4; i++) {
        unsigned int *place = &polygon[WORD_PLACE + i * 2], *texture = &polygon[WORD_TEXTURE + i * 2];

        *place = ((unsigned int)y[i >> 1] & 0xFFFF) << 16 | ((unsigned int)(i & 1 ? right : left) & 0xFFFF);
        *texture = (*texture & 0xFFFF0000u) | ((unsigned int)v[i >> 1] & 0xFF) << 8 |
                   (unsigned int)(i & 1 ? uEnd : u);
    }
    Psx_GsSortPoly(polygon, table, priority);
}

void Wide_SortStrip(const void *pages, int start, int top, int bottom, int vTop, int vBottom, void *table,
                    int priority)
{
    const unsigned int *page = pages;
    int y[2] = { top, bottom }, v[2] = { vTop, vBottom };
    int side;

    for (side = 0; side < 2; side++) {
        int x = side == 0 ? -PICTURE_HALF - sNow : PICTURE_HALF;
        int end = x + sNow;

        while (x < end) {
            /* START can be more than one strip to the left or to the right. */
            int column = ((x - start) % STRIP_COLUMNS + STRIP_COLUMNS) % STRIP_COLUMNS;
            int u = column % PAGE_COLUMNS;
            int next = x + PAGE_COLUMNS - u < end ? x + PAGE_COLUMNS - u : end;

            SortPart(page + column / PAGE_COLUMNS * POLYGON_WORDS, x, next, u, y, v, table, priority);
            x = next;
        }
    }
}

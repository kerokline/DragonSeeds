/*
 * The wide picture (wide_select.h, and include/wide.h for the game C).
 */
#include <stddef.h>
#include <string.h>

#include "gpu.h"
#include "gs_state.h"
#include "overlay.h"
#include "platform.h"
#include "wide.h"
#include "wide_field.h"
#include "wide_select.h"
#include "wide_text.h"

void Psx_GsSortBoxFill(GsBOXF *box, GsOT *table, int priority);
void Psx_GsSortPoly(void *polygon, GsOT *table, int priority);

#define PICTURE_HALF 160
#define PICTURE_LINES 240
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
static int sIsBattle;
static int sIsScene; /* a scene asked for the sides in this pass */
static int sIsKept;  /* the scene shows the sides of Wide_KeepSides in this pass */
static int sAnchor;

/* The page of the dialogue that the game draws now. */
#define TEXT_COLUMNS 19
#define TEXT_GLYPH_WIDTH 8
#define TEXT_ROW_HEIGHT 16
#define NAME_LENGTH 10
static TextPlace sText[TEXT_CELLS_MAX];

static void SetSides(int isOn)
{
    int columns = isOn ? sSelected : 0;

    /* The town with 21:9 has the places of 16:9 (docs/widescreen.md). */
    if (!sIsBattle && columns > Wide_RatioColumns(WIDE_16_9)) {
        columns = Wide_RatioColumns(WIDE_16_9);
    }

    /* Gpu_SetSides makes the sides black. */
    if (columns != sNow) {
        sNow = columns;
        Gpu_SetSides(sNow);
    }
}

/* The battles are the overlay VS. */
static void OverlayChanged(const char *image)
{
    sIsBattle = image != NULL && strcmp(image, "vs") == 0;
    /* A pass that loads an overlay can ask for the sides first. The screen then keeps them during the load. */
    if (!sIsScene) {
        SetSides(sIsBattle);
    }
}

/* The end of a pass of the main loop. The game then gives the GPU all that it drew in the pass. */
static void PassEnds(void)
{
    if (sAnchor != WIDE_CENTER) {
        Platform_Stop("A function did not set WIDE_CENTER before it ended.");
    }
    SetSides(sIsBattle || sIsScene);
    Gpu_ShowKeptSides(sIsKept);
    sIsScene = 0;
    sIsKept = 0;
}

void Wide_Scene(void)
{
    sIsScene = 1;
    SetSides(1);
}

void Wide_KeepSides(int line)
{
    Gpu_KeepSides(line);
}

void Wide_KeepField(void)
{
    static unsigned short sides[FIELD_LINES][2 * GPU_SIDE_MAX];

    WideField_Make(sides, sNow);
    Gpu_SetKeptSides(sides, sNow);
}

void Wide_KeptScene(void)
{
    Wide_Scene();
    sIsKept = 1;
}

void Wide_Anchor(int side)
{
    sAnchor = side;
    Gs_MoveDrawing(side * sNow);
}

/* Write a name of the save over the cells of the page. The game does not draw the cells after its end. */
static void PutName(short *glyphs, int cell, const short *name)
{
    int length = NAME_LENGTH, i;

    while (length > 0 && name[length - 1] == 0) {
        length--;
    }
    for (i = 0; i < NAME_LENGTH; i++) {
        if (cell + i >= 0 && cell + i < TEXT_ROWS * TEXT_COLUMNS) {
            glyphs[cell + i] = i < length ? name[i] : -1;
        }
    }
}

void Wide_Text(const short *page, int player, const short *playerName, int dragon, const short *dragonName)
{
    short glyphs[TEXT_ROWS * TEXT_COLUMNS];

    if (sNow == 0) {
        return;
    }
    memcpy(glyphs, page, sizeof(glyphs));
    if (dragonName != NULL) {
        PutName(glyphs, dragon, dragonName);
    }
    if (playerName != NULL) {
        PutName(glyphs, player, playerName);
    }
    WideText_Flow(glyphs, TEXT_COLUMNS, TEXT_COLUMNS + Wide_TextMore() / TEXT_GLYPH_WIDTH, sText);
}

void Wide_TextPage(const unsigned short *page, int count)
{
    short glyphs[TEXT_ROWS * TEXT_COLUMNS];
    int row = 0, column = 0, i;

    if (sNow == 0) {
        return;
    }
    memset(glyphs, 0, sizeof(glyphs));
    for (i = 0; i < count; i++) {
        if (page[i] >> 12 != 0) {
            row++;
            column = 0;
            continue;
        }
        if (row >= TEXT_ROWS || column >= TEXT_COLUMNS) {
            Platform_Stop("A page of a dialogue is larger than %d rows of %d glyphs.", TEXT_ROWS, TEXT_COLUMNS);
        }
        glyphs[row * TEXT_COLUMNS + column++] = (short)page[i];
    }
    WideText_Flow(glyphs, TEXT_COLUMNS, TEXT_COLUMNS + Wide_TextMore() / TEXT_GLYPH_WIDTH, sText);
}

int Wide_TextX(int cell, int x)
{
    return sNow == 0 ? x : sText[cell].column * TEXT_GLYPH_WIDTH;
}

int Wide_TextY(int cell, int y)
{
    return sNow == 0 ? y : sText[cell].row * TEXT_ROW_HEIGHT;
}

/* One half of the 2 * sNow more columns, in full glyphs. */
int Wide_TextMore(void)
{
    return sNow / TEXT_GLYPH_WIDTH * TEXT_GLYPH_WIDTH;
}

void Wide_Select(int ratio)
{
    sSelected = Wide_RatioColumns(ratio);
    Overlay_SetListener(OverlayChanged);
    Gs_SetSwapListener(PassEnds);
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

/* The color of the first line of the blue band of a dialogue over black: one half of 0, 0x32, 0x96. */
#define PANEL_ADDS 0x50000000 /* the attribute of a box that adds its color */
#define PANEL_GREEN 0x19
#define PANEL_BLUE 0x4B

void Wide_SortPanelSides(int x, int y, int w, int h, void *table, int priority)
{
    int left = x + sAnchor * sNow, right = left + w;
    GsBOXF box;
    int side;

    memset(&box, 0, sizeof(box));
    box.attribute = PANEL_ADDS;
    box.y = (short)y;
    box.h = (unsigned short)h;
    box.g = PANEL_GREEN;
    box.b = PANEL_BLUE;
    Gs_MoveDrawing(0);
    for (side = 0; side < 2; side++) {
        int start = side == 0 || left > PICTURE_HALF ? left : PICTURE_HALF;
        int end = side == 1 || right < -PICTURE_HALF ? right : -PICTURE_HALF;

        if (start < end) {
            box.x = (short)start;
            box.w = (unsigned short)(end - start);
            Psx_GsSortBoxFill(&box, table, priority);
        }
    }
    Gs_MoveDrawing(sAnchor * sNow);
}

void Wide_CoverSides(void *table, int priority)
{
    GsBOXF box;
    int side;

    memset(&box, 0, sizeof(box));
    box.y = -PICTURE_LINES / 2;
    box.w = (unsigned short)sNow;
    box.h = PICTURE_LINES;
    for (side = 0; side < 2; side++) {
        box.x = (short)(side == 0 ? -PICTURE_HALF - sNow : PICTURE_HALF);
        Psx_GsSortBoxFill(&box, table, priority);
    }
}

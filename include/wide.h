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
 *   WIDE_SCENE();                          this scene uses the sides in this pass of the main loop
 *   WIDE_KEEP_SIDES(line);                 the game copies its picture: keep the sides of the picture too
 *   WIDE_KEPT_SCENE();                     as WIDE_SCENE, and the kept sides are behind all that it draws
 *   WIDE_ANCHOR(WIDE_LEFT);                the next sprites, boxes and polygons go to the left edge
 *   WIDE_ANCHOR(WIDE_CENTER);              the next ones stay at their place
 *   WIDE_DO(Wide_CoverSides(...);)         the two sides are black over what the game draws next
 *   WIDE_DO(Wide_SortPanelSides(...);)    a blue panel is blue over the black sides too
 *   WIDE_TEXT(page, ...);                  the words of this page of a dialogue flow into longer rows
 *   WIDE_TEXT_PAGE(page, count);           the same for a page whose rows end with a code (DM and O1)
 *   WIDE_TEXT_X(cell, x), WIDE_TEXT_Y      the place of one glyph of the page. X is the retail place.
 *   WIDE_TEXT_MORE                         the more columns of the picture that a row has
 *
 * PS1 build (PSX): WIDE_COLUMNS is 0, and the other macros are nothing. So the retail code stays.
 *
 * Host build: the platform layer defines the functions (native/platform/wide.c).
 */
#ifdef PSX
#define WIDE_COLUMNS 0
#define WIDE_DO(...)
#define WIDE_SCENE()
#define WIDE_KEEP_SIDES(line)
#define WIDE_KEPT_SCENE()
#define WIDE_ANCHOR(side)
#define WIDE_TEXT(page, player, playerName, dragon, dragonName)
#define WIDE_TEXT_PAGE(page, count)
#define WIDE_TEXT_X(cell, x) (x)
#define WIDE_TEXT_Y(cell, y) (y)
#define WIDE_TEXT_MORE 0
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

/*
 * Make the two sides black again, over all that the game draws after this call with the same or a
 * lower priority. For a picture that the game cuts at the edges of the retail picture. TABLE is a GsOT.
 */
void Wide_CoverSides(void *table, int priority);

/*
 * The parts of a blue panel that are over the two black sides. Such a panel subtracts red and green from
 * the picture behind it, so it shows nothing over black. This function adds blue there. The place is that
 * of the panel, and the anchor moves it too. Call it before the panel, with the same table and priority.
 */
void Wide_SortPanelSides(int x, int y, int w, int h, void *table, int priority);

/*
 * A scene of the town has sides only if it asks for them in each pass. The battles have them always.
 * A scene that does not ask has black sides, so its panels can wait outside the picture. A scene is
 * never wider than 16:9. With 21:9, it has the places of 16:9, and black columns at its two sides.
 */
void Wide_Scene(void);

/*
 * The first battle ends with a copy of its last picture, and the next scene shows the copy. LINE is the first
 * line of the picture in the VRAM. The scene calls Wide_KeptScene in each pass, and the field goes on in the sides.
 */
void Wide_KeepSides(int line);
void Wide_KeptScene(void);

/* Make the kept sides for the picture of the field before the first battle, from the pictures of the arena. */
void Wide_KeepField(void);

/*
 * Move all that the game draws next: WIDE_LEFT to the left edge of the wide picture, and WIDE_RIGHT
 * to the right edge. The numbers of the game do not change, because the scenes test them. A panel
 * that comes in from its own edge moves as on the PS1. The function that sets an edge sets
 * WIDE_CENTER again before it ends. If not, the program stops at the end of the pass.
 */
enum { WIDE_LEFT = -1, WIDE_CENTER, WIDE_RIGHT };
void Wide_Anchor(int side);

/*
 * The rows of a dialogue. The picture has WIDE_COLUMNS more at each side. One half of these columns
 * makes the rows longer, and the other half is free space at the right of the text. PAGE is the first
 * glyph of the 3 rows. PLAYER and DRAGON are the cells of the page where a name starts. A name that is
 * null is not in the text. Only the US disc has this. The rows of the JP disc have no spaces and no
 * full stops between their parts, so the game cannot join them.
 */
void Wide_Text(const short *page, int player, const short *playerName, int dragon, const short *dragonName);
/*
 * The same for the dialogues of DM and O1. There, a page is COUNT codes. A code with its high 4 bits set
 * ends a row. The cell of a glyph is its row * 19 + its place in the row.
 */
void Wide_TextPage(const unsigned short *page, int count);
int Wide_TextX(int cell, int x);
int Wide_TextY(int cell, int y);
int Wide_TextMore(void);

#ifdef VERSION_JP
#define WIDE_TEXT(page, player, playerName, dragon, dragonName)
#define WIDE_TEXT_PAGE(page, count)
#define WIDE_TEXT_X(cell, x) (x)
#define WIDE_TEXT_Y(cell, y) (y)
#define WIDE_TEXT_MORE 0
#else
#define WIDE_TEXT(page, player, playerName, dragon, dragonName) Wide_Text(page, player, playerName, dragon, dragonName)
#define WIDE_TEXT_PAGE(page, count) Wide_TextPage(page, count)
#define WIDE_TEXT_X(cell, x) Wide_TextX(cell, x)
#define WIDE_TEXT_Y(cell, y) Wide_TextY(cell, y)
#define WIDE_TEXT_MORE Wide_TextMore()
#endif

#define WIDE_SCENE() Wide_Scene()
#define WIDE_KEEP_SIDES(line) Wide_KeepSides(line)
#define WIDE_KEPT_SCENE() Wide_KeptScene()
#define WIDE_ANCHOR(side) Wide_Anchor(side)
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

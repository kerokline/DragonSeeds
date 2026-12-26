#ifndef WIDE_TEXT_H
#define WIDE_TEXT_H
/*
 * The rows of a dialogue in the wide picture. A page of a dialogue is a table of 3 rows. The PS1
 * game cuts each sentence into short rows. Here the words of one page flow into longer rows.
 */
enum { TEXT_ROWS = 3, TEXT_CELLS_MAX = 64, TEXT_SPACE = 0xFA0 };

typedef struct {
    short column; /* in glyphs, from the start of the row */
    short row;
} TextPlace;

/*
 * Give each cell of a page its place. GLYPHS has TEXT_ROWS rows of COLUMNS cells. 0 is an empty
 * cell, TEXT_SPACE is a space, and -1 is a cell that the game does not draw. The new rows have WIDTH
 * glyphs, and WIDTH is COLUMNS or more. So a page never has more rows than before. An empty row
 * stays between the rows before and after it. The free cells between two words and at the start of a
 * page stay free, and have their places too, because the game draws the picture of a button there.
 */
void WideText_Flow(const short *glyphs, int columns, int width, TextPlace *places);

#endif

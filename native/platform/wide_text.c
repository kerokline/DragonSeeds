/*
 * The flow of the words of a dialogue (wide_text.h). It knows nothing of the game or of the picture.
 */
#include "wide_text.h"

static int IsWord(int glyph)
{
    return glyph > 0 && glyph != TEXT_SPACE;
}

void WideText_Flow(const short *glyphs, int columns, int width, TextPlace *places)
{
    int row = 0, column = 0; /* the place after the last word */
    int spaces = 0;          /* before the next word */
    int isEmpty = 1;         /* no word yet in the row of the table */
    int cells = TEXT_ROWS * columns;
    int hasWord = 0, emptyRows = 0;
    int i, k;

    for (i = 0; i < cells; i++) {
        places[i].column = (short)column;
        places[i].row = (short)row;
    }
    for (i = 0; i < cells;) {
        int rowEnd = (i / columns + 1) * columns;
        int length = 0;

        if (i % columns == 0) {
            isEmpty = 1;
        }
        if (IsWord(glyphs[i])) {
            /* A word ends at the end of its row. A name can have cells with no glyph after it. */
            for (k = i; k < rowEnd && (IsWord(glyphs[k]) || glyphs[k] == -1); k++) {
                length += glyphs[k] != -1;
            }
            if (isEmpty && hasWord) {
                spaces = 1;
            }
            if (emptyRows != 0 && hasWord) {
                row += 1 + emptyRows;
                column = 0;
            } else if (column != 0 && column + spaces + length > width) {
                row++;
                column = 0;
            } else if (column != 0) {
                column += spaces;
            } else if (!hasWord && i < columns) {
                column = spaces; /* the free cells at the start of a page: the game draws a button there */
            }
            for (; i < k; i++) {
                places[i].column = (short)column;
                places[i].row = (short)row;
                column += glyphs[i] != -1;
            }
            spaces = 0;
            isEmpty = 0;
            emptyRows = 0;
            hasWord = 1;
        } else {
            /* The game can draw a button in the free cells between two words. */
            places[i].column = (short)(column + spaces < width ? column + spaces : width - 1);
            places[i].row = (short)row;
            spaces += glyphs[i] != -1;
            i++;
        }
        if (i == rowEnd && isEmpty) {
            emptyRows++;
        }
    }
}

/*
 * The test of the flow of the words of a dialogue (platform/wide_text.h). The texts are invented.
 * In a text here, '_' is a space, '.' is an empty cell, and '#' is a cell that the game does not draw.
 */
#include <stdio.h>
#include <string.h>

#include "wide_text.h"

#define COLUMNS 8

static int sBad;

static void Check(const char *name, const char *page, int width, const char *expected)
{
    short glyphs[TEXT_ROWS * COLUMNS];
    TextPlace places[TEXT_ROWS * COLUMNS];
    char found[TEXT_ROWS][TEXT_CELLS_MAX];
    char text[TEXT_ROWS * (TEXT_CELLS_MAX + 1)] = "";
    int i;

    memset(found, 0, sizeof(found));
    for (i = 0; i < TEXT_ROWS * COLUMNS; i++) {
        glyphs[i] = page[i] == '_' ? TEXT_SPACE : page[i] == '.' ? 0 : page[i] == '#' ? -1 : page[i];
    }
    WideText_Flow(glyphs, COLUMNS, width, places);
    for (i = 0; i < TEXT_ROWS * COLUMNS; i++) {
        if (glyphs[i] <= 0 || glyphs[i] == TEXT_SPACE) {
            continue;
        }
        if (places[i].row < 0 || places[i].row >= TEXT_ROWS || places[i].column < 0 || places[i].column >= width ||
            found[places[i].row][places[i].column] != 0) {
            printf("FAIL %s: the cell %d has the place %d, %d\n", name, i, places[i].column, places[i].row);
            sBad++;
            return;
        }
        found[places[i].row][places[i].column] = (char)glyphs[i];
    }
    for (i = 0; i < TEXT_ROWS; i++) {
        int k, length = 0;

        for (k = 0; k < width; k++) {
            length = found[i][k] != 0 ? k + 1 : length;
        }
        for (k = 0; k < length; k++) {
            found[i][k] = found[i][k] != 0 ? found[i][k] : ' ';
        }
        strcat(strcat(text, i != 0 ? "/" : ""), found[i]);
    }
    if (strcmp(text, expected) != 0) {
        printf("FAIL %s: \"%s\" is not \"%s\"\n", name, text, expected);
        sBad++;
    }
}

int main(void)
{
    Check("the words go up", "one_two.six_ten.end.....", 12, "one two six/ten end/");
    Check("the same width", "one_two.six_ten.end.....", 8, "one two/six ten/end");
    Check("a word that just fits", "one_two.six.....end.....", 11, "one two six/end/");
    Check("full rows", "abcdefghijklmnopqrstuvwx", 12, "abcdefgh/ijklmnop/qrstuvwx");
    Check("an empty row stays", "one.............end.....", 12, "one//end");
    Check("an empty first row", "........one.....end.....", 12, "one end//");
    Check("an empty page", "........................", 12, "//");
    Check("a short name", "Bob###,.you_ok?.........", 12, "Bob, you ok?//");
    Check("an empty cell in a row", "by......2x..5...........", 12, "by 2x  5//");
    Check("free cells at the start of a page", "__go_up.now.............", 12, "  go up now//");
    Check("free cells in a row", "a_cat...hit__a_b........", 12, "a cat hit  a/b/");
    if (sBad == 0) {
        printf("ok   the flow of the words\n");
    }
    return sBad != 0;
}

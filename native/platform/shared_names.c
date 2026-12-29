/* One set of names for the breeding in the two games (shared_names.h). */
#include "shared_names.h"

#include <string.h>

#include "data_load.h"
#include "platform.h"

/* The most codes of a typed name, on the two discs. */
#define MOST_CODES 10

typedef unsigned int Key[MOST_CODES];

/* The character of a code, with no capital letters, no wide Latin letters, and one kana set. A code
   that is not a character gives a number that no character has. */
static unsigned int Fold(unsigned int code)
{
    const TextMap *map = gGame->text;
    unsigned int c = 0x110000 + code;
    size_t i;

    for (i = 0; i < map->map_count; i++) {
        if (map->map[i].code == code) {
            c = map->map[i].character;
            break;
        }
    }
    if (c >= 0xFF01 && c <= 0xFF5E) { /* the wide form of an ASCII character */
        c -= 0xFEE0;
    }
    if (c >= 'A' && c <= 'Z') {
        c += 'a' - 'A';
    }
    if (c >= 0x30A1 && c <= 0x30F6) { /* katakana */
        c -= 0x60;
    }
    return c;
}

/* The text that the search compares. A code of 0 is a space, or the end of the name. */
static void MakeKey(const short *text, int codes, Key key)
{
    int i, used = 0;

    memset(key, 0, sizeof(Key));
    for (i = 0; i < codes; i++) {
        if (text[i] != 0) {
            key[used++] = Fold((unsigned short)text[i]);
        }
    }
}

/* The key of a form. A character of UTF-8 has one lead byte, and a form has no spaces. */
static void FormKey(const char *form, int codes, Key key)
{
    unsigned short row[MOST_CODES];
    short text[MOST_CODES];
    const char *s, *problem = "It is too long.";
    size_t at, count = 0, i;

    for (s = form; *s != 0; s++) {
        count += (*s & 0xC0) != 0x80;
    }
    if (count <= (size_t)codes) {
        problem = Text_ToCodes(form, strlen(form), row, count, &at);
    }
    if (problem != NULL) {
        Platform_Stop("The shared name %s is not correct. %s This is an error of the build.", form, problem);
    }
    for (i = 0; i < count; i++) {
        text[i] = (short)row[i];
    }
    MakeKey(text, (int)count, key);
}

const short *SharedNames_Find(const short *text, const short *const *lists, int width, int codes)
{
    int isUs = strcmp(gGame->disc, "us") == 0, list, row, i;
    const SharedForm *form;
    Key typed, other;

    if (codes > MOST_CODES || codes > width) {
        Platform_Stop("A name of %d codes is too long for the shared names. This is an error of the build.", codes);
    }
    MakeKey(text, codes, typed);
    if (typed[0] == 0) {
        return text;
    }
    for (form = isUs ? gSharedFormsUs : gSharedFormsJp; form->form != NULL; form++) {
        FormKey(form->form, codes, other);
        if (memcmp(typed, other, sizeof(Key)) == 0) {
            return lists[form->list] + form->row * width;
        }
    }
    for (list = 0; list < SHARED_LISTS; list++) {
        for (row = 0; lists[list][row * width] != 0; row++) {
            MakeKey(lists[list] + row * width, codes, other);
            if (memcmp(typed, other, sizeof(Key)) != 0) {
                continue;
            }
            for (i = 0; isUs && i < gSharedMoveCount; i++) {
                if (gSharedMovesUs[i].list == list && gSharedMovesUs[i].row == row) {
                    return lists[gSharedMovesUs[i].toList] + gSharedMovesUs[i].toRow * width;
                }
            }
            return lists[list] + row * width;
        }
    }
    return text;
}

#ifndef SHARED_NAMES_FIND_H
#define SHARED_NAMES_FIND_H
/*
 * The rule "shared-names" (rules.h), for the host build only. The PS1 build has none of this.
 *
 * TEXT is the typed name, CODES glyph codes. LISTS has the eight name lists of the disc. Each row of a
 * list has WIDTH codes, and a row with a first code of 0 ends the list. The result is the row of the
 * lists that has the effect of the name, or TEXT if the name has no effect.
 */
enum { SHARED_LISTS = 8 };

const short *SharedNames_Find(const short *text, const short *const *lists, int width, int codes);

#endif

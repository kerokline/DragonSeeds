#ifndef SHARED_NAMES_H
#define SHARED_NAMES_H
/*
 * The rule "shared-names" (include/rules.h): a name of a new dragon has the same effect on its growth
 * in the two games. docs/shared-names.md has the design, and native/data/shared-names.json has the names.
 * The game C calls SharedNames_Find (src/job/sm/800CE924.c), which include/shared_names_find.h declares.
 */
#include "shared_names_find.h"

/* A name of the other disc, as the player types it in this game (UTF-8), and a row of this disc with
   the same effect and the same replies of the host. A form of NULL ends a table. */
typedef struct {
    const char *form;
    unsigned char list, row; /* from 0 */
} SharedForm;

/* A name of the US disc that the JP disc has in another list. The JP list applies to the two games. */
typedef struct {
    unsigned char list, row;     /* its first place on the US disc, from 0 */
    unsigned char toList, toRow; /* a row of the US disc with the effect of the JP list */
} SharedMove;

/* tools/native/shared_names.py writes these tables to shared_names_table.c. */
extern const SharedForm gSharedFormsUs[], gSharedFormsJp[];
extern const SharedMove gSharedMovesUs[];
extern const int gSharedMoveCount;

#endif

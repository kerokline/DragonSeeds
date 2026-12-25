#ifndef TEST_DISC_H
#define TEST_DISC_H
/*
 * The disc of a test program. The first word of the command is the disc, us or jp:
 *
 *     sound-test jp state
 *
 * The function selects that disc for the platform layer and removes the word.
 */
#include <stdio.h>
#include <stdlib.h>

#include "disc_version.h"

static void TakeDisc(int *argc, char ***argv)
{
    if (*argc < 2 || !Version_Select((*argv)[1])) {
        fputs("Give the disc, us or jp, as the first word of the command.\n", stderr);
        exit(2);
    }
    (*argv)[1] = (*argv)[0];
    (*argv)++;
    (*argc)--;
}

#endif

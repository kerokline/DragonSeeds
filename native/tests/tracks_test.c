/*
 * The test of the names of the music (tracks.h): the table, and the file of the names.
 *
 *   tracks-test FOLDER    FOLDER must be there. The test writes track-names.txt in it
 */
#include <stdio.h>
#include <string.h>

#include "tracks.h"

static int sErrors;

static void Check(const char *name, int isGood)
{
    if (!isGood) {
        printf("ERROR: %s.\n", name);
        sErrors++;
    }
}

int main(int argc, char **argv)
{
    char path[1024];
    int i, j;

    if (argc != 2 || snprintf(path, sizeof path, "%s/track-names.txt", argv[1]) >= (int)sizeof path) {
        return 2;
    }
    for (i = 0; i < TRACK_COUNT; i++) {
        Check("a track has an id, a name and a place", gTracks[i].id != NULL && gTracks[i].name != NULL && gTracks[i].where != NULL);
        Check("the tracks of one kind are together", i == 0 || gTracks[i].kind >= gTracks[i - 1].kind);
        Check("our name has room", strlen(gTracks[i].name) < TRACK_NAME_ROOM);
        for (j = 0; j < i; j++) {
            Check("two tracks are different", strcmp(gTracks[i].id, gTracks[j].id) != 0 &&
                  (gTracks[i].is_stream != gTracks[j].is_stream || gTracks[i].number != gTracks[j].number));
        }
    }
    remove(path);
    Tracks_LoadNames(argv[1]);
    Check("our name", strcmp(Tracks_Name(2), gTracks[2].name) == 0);
    Tracks_SetName(2, "  A song = mine #1 ");
    Tracks_SetName(24, "123456789012345678901234567890123456789");
    Tracks_LoadNames(argv[1]);
    Check("a name from the file", strcmp(Tracks_Name(2), "A song = mine #1") == 0);
    Check("a long name", strcmp(Tracks_Name(24), "12345678901234567890123456789012345") == 0);
    Tracks_SetName(2, " ");
    Tracks_SetName(24, gTracks[24].name);
    Tracks_LoadNames(argv[1]);
    Check("our name is back", strcmp(Tracks_Name(2), gTracks[2].name) == 0 && strcmp(Tracks_Name(24), gTracks[24].name) == 0);
    printf("%d errors.\n", sErrors);
    return sErrors != 0;
}

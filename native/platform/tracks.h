#ifndef TRACKS_H
#define TRACKS_H
/*
 * The music of the game, for the jukebox (docs/launcher.md, "The jukebox").
 *
 * The disc keeps its sounds in four forms, and the form tells music from sound effects:
 *
 *     SND/BGM/   12 songs: notes and instruments for the sound chip. All of them are music.
 *     SND/SE/    the sound effects. They are not here.
 *     XA/ALL0    8 streams: the music of the battles.
 *     XA/ALL1    5 streams: the prologue, the ending and the results of a battle. The game does not use the
 *                other three. They are copies of the prologue.
 *     XA/ALL2, XA/ALL3   32 voices of 2 seconds for the breeding. They are not here.
 *
 * The disc has no names for the music. A name here tells where the game plays the track, and the player can
 * give it another one. The names of the player are in the file track-names.txt of the home folder:
 *
 *     bgm04 = My town song
 *
 * A line with # at its start is a comment. A track with no line keeps its name from the table.
 */

typedef enum { TRACK_PLACE, TRACK_BATTLE, TRACK_SCENE, TRACK_KINDS } TrackKind;

typedef struct {
    const char *id;     /* in the file of the names: the file of the disc, and the channel of a stream */
    TrackKind kind;
    int is_stream;      /* 1 for a stream of the CD, 0 for a song of the sound chip */
    int number;         /* the argument of Snd_PlayXa for a stream, and of Snd_LoadBgm for a song */
    int seconds;        /* the length of a stream. 0 for a song: it goes back to its start with no end */
    const char *name;   /* our name */
    const char *where;  /* where the game plays it */
} Track;

/* The most bytes in a name of the player, with the 0 at the end. */
#define TRACK_NAME_ROOM 36

#define TRACK_COUNT 25
extern const Track gTracks[TRACK_COUNT]; /* the tracks of one kind are together */

/* Read the names of the player in the folder HOME. With no file, there are none. A line that is not correct
   stops the program with its number. */
void Tracks_LoadNames(const char *home);

/* The name of the player, or our name if there is none. */
const char *Tracks_Name(int track);

/* Give a track the name NAME, and write the file. An empty name, or our name, brings our name back. */
void Tracks_SetName(int track, const char *name);

#endif

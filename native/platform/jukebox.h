#ifndef JUKEBOX_H
#define JUKEBOX_H
/*
 * The jukebox: the player selects a track of the game (tracks.h), listens to it, and can give it a name.
 *
 * The main loop of the game runs, and the jukebox is in the place of its modes, as the dragon gallery
 * (gallery.h). The functions of the game play the music, so it has the sound of the game.
 */
#include "display.h"
#include "gallery.h"

/* The part in the game C, one for each disc (jukebox_game.c). */
typedef struct {
    /* Start the sound as the game does it in its mode 1. */
    void (*start)(void);
    /* Play from the start. NUMBER is the one of Track. Call STOP first. */
    void (*play_song)(int number);
    void (*play_stream)(int number);
    void (*stop)(void);
    /* Call it in each pass while a track plays. The result is 0 after the end of the track. */
    int (*goes_on)(int isStream);
} JukeboxGame;

extern const JukeboxGame us_gJukebox, jp_gJukebox;

/* LOOP gives the main loop and the buttons. The file of the names is in the folder HOME. The circle button and
   Escape end the program. Call it before the game starts. */
void Jukebox_StartView(const JukeboxGame *game, const GalleryGame *loop, const char *home);

/* The picture of the jukebox, or null if it is not there. */
const DisplayPicture *Jukebox_Picture(void);

#endif

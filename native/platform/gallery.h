#ifndef GALLERY_H
#define GALLERY_H
/*
 * The dragon gallery: a picture of each form of each dragon family.
 *
 * The game draws them itself, with the functions and the camera angle of the town map
 * (TownMap_Run, src/job/sm/800A0040.c). The distance is also that of the town map, so all pictures
 * have the same scale. No overlay is necessary: the main program of the game has all functions for
 * the models.
 *
 * A picture is two times as large as the screen of the game. The game draws it in four parts.
 */
#define GALLERY_SCALE 2

#include "display.h"

/* The buttons of the PS1 controller, as the game keeps them (gPadHeld). */
enum {
    GALLERY_L2 = 0x1,
    GALLERY_R2 = 0x2,
    GALLERY_L1 = 0x4,
    GALLERY_R1 = 0x8,
    GALLERY_TRIANGLE = 0x10,
    GALLERY_CIRCLE = 0x20,
    GALLERY_CROSS = 0x40,
    GALLERY_SQUARE = 0x80,
    GALLERY_UP = 0x1000,
    GALLERY_RIGHT = 0x2000,
    GALLERY_DOWN = 0x4000,
    GALLERY_LEFT = 0x8000
};

/* PRESSED is for one pass. REPEAT comes again while the player holds the button. */
typedef struct {
    unsigned int held, pressed, repeat;
} GalleryButtons;

/* The part in the game C, one for each disc (gallery_game.c). */
typedef struct {
    /* Call FRAME in each pass of the main loop, in place of the mode of the game. */
    void (*take_over)(void (*frame)(void));
    /* The row and the column of gDragonFiles. The dragon gets the angle and the distance of the town map. */
    void (*load)(int species, int form);
    /* Select an animation of the dragon, 0 to 11. The result is the number of its pictures. */
    int (*set_motion)(int animation);
    /* TURN is 0x1000 for a full turn. The ground stays at the same line of the screen. */
    void (*place)(int turn, int distance);
    /* Draw a PICTURE of the animation. The background has the color BACK: red, green and blue. */
    void (*draw)(int picture, const unsigned char back[3]);
    /* The same, but one part of the large picture: its COLUMN and LINE are from 0 to GALLERY_SCALE - 1.
       Do not use it after PLACE. */
    void (*draw_part)(int picture, int column, int line, const unsigned char back[3]);
    void (*read_buttons)(GalleryButtons *buttons);
} GalleryGame;

extern const GalleryGame us_gGallery, jp_gGallery;

/* The families, as text: the last digit of the species. NULL is all of them. The result is 0 if there
   is no such family. */
int Gallery_SelectFamily(const char *family);

/* Write each form to a file in FOLDER, which must be there. The program ends after the last file.
   Call it before the game starts.

   With no motion, a file is the first picture of the idle animation: a BMP file with 32 bits, and the
   fourth byte of a pixel is its opacity. With MOTION, a file has all pictures of the idle animation, one
   after the other, on a background with one color. It has 3 bytes for each pixel, and no header.
   tools/native/gallery.py makes GIF files from these. */
void Gallery_Start(const GalleryGame *game, const char *folder, int motion);

/* The live gallery (gallery_view.c): the player selects the dragon with the buttons. The circle button and
   Escape end the program. Call it before the game starts. */
void Gallery_StartView(const GalleryGame *game);

/* The picture of the live gallery with its words, or null if it is not there. */
const DisplayPicture *Gallery_Picture(void);

#endif

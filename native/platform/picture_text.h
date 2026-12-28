#ifndef PICTURE_TEXT_H
#define PICTURE_TEXT_H
/*
 * Our own words in a picture of the program (display.h), with the letters of the launcher (ui_font.h). The
 * dragon gallery and the jukebox use it. A character that is not in the font shows a box.
 */
#include "display.h"

typedef struct {
    unsigned char part[3]; /* red, green, blue */
} PictureColor;

int PictureText_Width(const char *text, int scale);

/* The text with a dark shadow. A part outside the picture does not show. */
void PictureText_Put(DisplayPicture *picture, int x, int y, int scale, const char *text, const PictureColor *color);

#endif

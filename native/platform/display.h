#ifndef DISPLAY_H
#define DISPLAY_H
/*
 * The picture that the screen shows, made from the VRAM (gpu.h).
 */

#include "gpu.h"

#define DISPLAY_WIDTH_MAX GPU_VRAM_WIDTH
#define DISPLAY_HEIGHT_MAX GPU_VRAM_HEIGHT

typedef struct {
    int width, height;
    int scale; /* the pixels for each pixel of the PS1, in the two directions. It is more than 1 only with FINE */
    /* Three bytes for each pixel: red, green and blue. */
    unsigned char pixels[DISPLAY_HEIGHT_MAX][DISPLAY_WIDTH_MAX][3];
    /* With a SCALE of more than 1, the pixels of the fine picture (Gpu_StartFine) in place of the ones above: WIDTH in
       each line, as 0x00RRGGBB. A graphics card takes this form with no change. */
    unsigned int *fine;
    /* The fine picture on the graphics card in place of FINE (fine_card.h), or null. The picture owns one use of it. */
    FineTexture *card;
    unsigned int number; /* two pictures with the same number are the same. 0: the program does not know */
} DisplayPicture;

/* If the display is off, the picture is black. */
void Display_Read(DisplayPicture *picture);

/* The same with COLUMNS more columns at each side. They are black where the GPU has no sides
   (Gpu_SetSides). */
void Display_ReadWide(DisplayPicture *picture, int columns);

/* Give PICTURE the memory for a fine picture with the largest scale that it can have, SCALE. */
void Display_MakeFine(DisplayPicture *picture, int scale);

/* The same as Display_ReadWide, from the fine picture of the renderer (GPU_HAS_FINE_PICTURE). The display must show 320 columns and 240 lines.
   The result is 0, with no picture, if the graphics card had an error. */
int Display_ReadFine(DisplayPicture *picture, int columns);

/* SMALL gets one pixel for each pixel of the PS1. It is the mean of those of PICTURE. */
void Display_Shrink(const DisplayPicture *picture, DisplayPicture *small);

/* Write a picture to a BMP file. */
void Display_WriteFile(const DisplayPicture *picture, const char *path);

#endif

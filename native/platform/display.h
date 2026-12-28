#ifndef DISPLAY_H
#define DISPLAY_H
/*
 * The picture that the screen shows, made from the VRAM (gpu.h).
 */

#include "gpu.h"

/* The largest picture is a fine one (Gpu_StartFine), or one from the VRAM. */
#define DISPLAY_WIDTH_MAX GPU_FINE_COLUMNS
#define DISPLAY_HEIGHT_MAX GPU_FINE_LINES

/* Three bytes for each pixel: red, green and blue. */
typedef struct {
    int width, height;
    int scale; /* the pixels for each pixel of the PS1, in the two directions: 1, or GPU_FINE */
    unsigned char pixels[DISPLAY_HEIGHT_MAX][DISPLAY_WIDTH_MAX][3];
} DisplayPicture;

/* If the display is off, the picture is black. */
void Display_Read(DisplayPicture *picture);

/* The same with COLUMNS more columns at each side. They are black where the GPU has no sides
   (Gpu_SetSides). */
void Display_ReadWide(DisplayPicture *picture, int columns);

/* The same from the fine picture. The display must show 320 columns and 240 lines. */
void Display_ReadFine(DisplayPicture *picture, int columns);

/* SMALL gets one pixel for each pixel of the PS1. It is the mean of those of PICTURE. */
void Display_Shrink(const DisplayPicture *picture, DisplayPicture *small);

/* Write a picture to a BMP file. */
void Display_WriteFile(const DisplayPicture *picture, const char *path);

#endif

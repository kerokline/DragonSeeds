#ifndef DISPLAY_H
#define DISPLAY_H
/*
 * The picture that the screen shows, made from the VRAM (gpu.h).
 */

#define DISPLAY_WIDTH_MAX 1024
#define DISPLAY_HEIGHT_MAX 512

/* Three bytes for each pixel: red, green and blue. */
typedef struct {
    int width, height;
    unsigned char pixels[DISPLAY_HEIGHT_MAX][DISPLAY_WIDTH_MAX][3];
} DisplayPicture;

/* If the display is off, the picture is black. */
void Display_Read(DisplayPicture *picture);

/* The same with COLUMNS more columns at each side. They are black where the GPU has no sides
   (Gpu_SetSides). */
void Display_ReadWide(DisplayPicture *picture, int columns);

/* Write a picture to a BMP file. */
void Display_WriteFile(const DisplayPicture *picture, const char *path);

#endif

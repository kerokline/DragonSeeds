#ifndef LIBGPU_FONT_H
#define LIBGPU_FONT_H

/* The color table and the picture of the letters of LIBGPU. */
#define FONT_SIZE 0xA00

/* Read them from the disc. The program stops if they are not the ones that it knows. */
void Font_Read(unsigned char *font);

#endif

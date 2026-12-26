/*
 * The picture that the screen shows (display.h).
 *
 * The size comes from the two ranges of the display and from its mode (psx-spx, "GPU
 * Display Control Commands"). The picture has one pixel for each pixel of the VRAM: it
 * does not have the shape of a television.
 */
#include <stdio.h>
#include <string.h>

#include "display.h"
#include "gpu.h"
#include "platform.h"

#define MODE_480_LINES 0x24 /* the two bits: 480 lines, and interlaced */
#define MODE_24_BITS 0x10

/* The clocks of the GPU for one pixel. */
static int PixelClocks(unsigned int mode)
{
    static const int clocks[] = { 10, 8, 5, 4 };

    return mode & 0x40 ? 7 : clocks[mode & 3];
}

static int Limit(int value, int high)
{
    return value < 0 ? 0 : value > high ? high : value;
}

/* A byte of the VRAM. The picture with 24 bits has three of them for each pixel. */
static unsigned char VramByte(int column, int line)
{
    unsigned int pair = gGpuVram[line & (GPU_VRAM_HEIGHT - 1)][column / 2 & (GPU_VRAM_WIDTH - 1)];

    return (unsigned char)(column & 1 ? pair >> 8 : pair);
}

/* Part I of a pixel of 15 bits, with 8 bits. */
static unsigned char ColorPart(unsigned int pixel, int i)
{
    unsigned int part = pixel >> i * 5 & 0x1F;

    return (unsigned char)(part << 3 | part >> 2);
}

void Display_Read(DisplayPicture *picture)
{
    const GpuDisplay *display = Gpu_GetDisplay();
    int x, y, i;

    memset(picture->pixels, 0, sizeof(picture->pixels));
    /* The GPU makes the width a multiple of 4. */
    picture->width = ((display->right - display->left) / PixelClocks(display->mode) + 2) & ~3;
    picture->height = display->bottom - display->top;
    if ((display->mode & MODE_480_LINES) == MODE_480_LINES) {
        picture->height *= 2;
    }
    picture->width = Limit(picture->width, DISPLAY_WIDTH_MAX);
    picture->height = Limit(picture->height, DISPLAY_HEIGHT_MAX);
    if (!display->on) {
        return;
    }
    for (y = 0; y < picture->height; y++) {
        for (x = 0; x < picture->width; x++) {
            unsigned int pixel = gGpuVram[(display->y + y) & (GPU_VRAM_HEIGHT - 1)]
                                         [(display->x + x) & (GPU_VRAM_WIDTH - 1)];

            for (i = 0; i < 3; i++) {
                picture->pixels[y][x][i] = display->mode & MODE_24_BITS
                                               ? VramByte(display->x * 2 + x * 3 + i, display->y + y)
                                               : ColorPart(pixel, i);
            }
        }
    }
}

void Display_ReadWide(DisplayPicture *picture, int columns)
{
    const GpuDisplay *display = Gpu_GetDisplay();
    int sides = Gpu_Sides();
    int width, x, y, i;

    Display_Read(picture);
    width = picture->width;
    if (columns == 0 || width == 0 || width + 2 * columns > DISPLAY_WIDTH_MAX) {
        return;
    }
    picture->width += 2 * columns;
    for (y = 0; y < picture->height; y++) {
        unsigned char(*line)[3] = picture->pixels[y];

        memmove(line[columns], line[0], (size_t)width * 3);
        memset(line[0], 0, (size_t)columns * 3);
        memset(line[columns + width], 0, (size_t)columns * 3);
        if (sides > columns || width != GPU_PICTURE_WIDTH || !display->on || (display->mode & MODE_24_BITS)) {
            continue;
        }
        /* A scene can have fewer sides than the picture. It is then in the center. */
        for (x = 0; x < 2 * sides; x++) {
            for (i = 0; i < 3; i++) {
                line[columns - sides + (x < sides ? x : x + width)][i] =
                    ColorPart(gGpuSides[(display->y + y) & (GPU_VRAM_HEIGHT - 1)][x], i);
            }
        }
    }
}

static void Put32(unsigned char *place, unsigned int value)
{
    int i;

    for (i = 0; i < 4; i++) {
        place[i] = (unsigned char)(value >> i * 8);
    }
}

void Display_WriteFile(const DisplayPicture *picture, const char *path)
{
    unsigned char header[54] = { 'B', 'M' };
    unsigned char line[DISPLAY_WIDTH_MAX * 3];
    size_t size = (size_t)(picture->width * 3 + 3) & ~(size_t)3;
    FILE *file = fopen(path, "wb");
    int ok, x, y;

    Put32(&header[2], (unsigned int)(sizeof(header) + size * (size_t)picture->height));
    Put32(&header[10], sizeof(header));
    Put32(&header[14], 40);
    Put32(&header[18], (unsigned int)picture->width);
    Put32(&header[22], (unsigned int)picture->height);
    Put32(&header[26], 24u << 16 | 1);
    ok = file != NULL && fwrite(header, sizeof(header), 1, file) == 1;
    /* The first line of the file is the lowest one, and blue is the first byte. */
    memset(line, 0, sizeof(line));
    for (y = picture->height - 1; y >= 0 && ok; y--) {
        for (x = 0; x < picture->width; x++) {
            line[x * 3] = picture->pixels[y][x][2];
            line[x * 3 + 1] = picture->pixels[y][x][1];
            line[x * 3 + 2] = picture->pixels[y][x][0];
        }
        ok = size == 0 || fwrite(line, size, 1, file) == 1;
    }
    if (file != NULL && fclose(file) != 0) {
        ok = 0;
    }
    if (!ok) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
}

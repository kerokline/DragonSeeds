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

    picture->scale = 1;
    /* The GPU makes the width a multiple of 4. */
    picture->width = ((display->right - display->left) / PixelClocks(display->mode) + 2) & ~3;
    picture->height = display->bottom - display->top;
    if ((display->mode & MODE_480_LINES) == MODE_480_LINES) {
        picture->height *= 2;
    }
    picture->width = Limit(picture->width, GPU_VRAM_WIDTH);
    picture->height = Limit(picture->height, GPU_VRAM_HEIGHT);
    memset(picture->pixels, 0, (size_t)picture->height * sizeof(picture->pixels[0]));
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
    if (columns == 0 || width == 0 || width + 2 * columns > GPU_VRAM_WIDTH) {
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

/* The work of Display_ReadFine, for its threads. */
#define FINE_BANDS 8
static struct {
    DisplayPicture *picture;
    int sides, black, width;
} sFine;
static unsigned char sColors[0x8000][3];

static void ReadFineBand(int band)
{
    int y, x;

    for (y = GPU_FINE_LINES * band / FINE_BANDS; y < GPU_FINE_LINES * (band + 1) / FINE_BANDS; y++) {
        const unsigned short *from = &gGpuFine[y][(GPU_SIDE_MAX - sFine.sides) * GPU_FINE];
        unsigned char(*line)[3] = sFine.picture->pixels[y];

        memset(line, 0, (size_t)sFine.black * 3);
        line += sFine.black;
        for (x = 0; x < sFine.width; x++) {
            const unsigned char *color = sColors[from[x] & 0x7FFF];

            line[x][0] = color[0];
            line[x][1] = color[1];
            line[x][2] = color[2];
        }
        memset(line[sFine.width], 0, (size_t)sFine.black * 3);
    }
}

void Display_ReadFine(DisplayPicture *picture, int columns)
{
    static int isReady;
    int x, i;

    for (x = 0; !isReady && x < 0x8000; x++) {
        for (i = 0; i < 3; i++) {
            sColors[x][i] = ColorPart((unsigned int)x, i);
        }
    }
    isReady = 1;
    sFine.picture = picture;
    sFine.sides = Gpu_Sides() < columns ? Gpu_Sides() : columns;
    sFine.black = (columns - sFine.sides) * GPU_FINE;
    sFine.width = (GPU_PICTURE_WIDTH + 2 * sFine.sides) * GPU_FINE;
    picture->scale = GPU_FINE;
    picture->width = sFine.width + 2 * sFine.black;
    picture->height = GPU_FINE_LINES;
    Gpu_Run(ReadFineBand, FINE_BANDS);
}

void Display_Shrink(const DisplayPicture *picture, DisplayPicture *small)
{
    int scale = picture->scale, x, y, i, row, column;

    small->scale = 1;
    small->width = picture->width / scale;
    small->height = picture->height / scale;
    for (y = 0; y < small->height; y++) {
        for (x = 0; x < small->width; x++) {
            int sum[3] = { 0, 0, 0 };

            for (row = 0; row < scale; row++) {
                const unsigned char(*from)[3] = &picture->pixels[y * scale + row][x * scale];

                for (column = 0; column < scale; column++) {
                    for (i = 0; i < 3; i++) {
                        sum[i] += from[column][i];
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                small->pixels[y][x][i] = (unsigned char)((sum[i] + scale * scale / 2) / (scale * scale));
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

/*
 * The picture that the screen shows (display.h).
 *
 * The size comes from the two ranges of the display and from its mode (psx-spx, "GPU
 * Display Control Commands"). The picture has one pixel for each pixel of the VRAM: it
 * does not have the shape of a television.
 */
#include <stdio.h>
#include <stdlib.h>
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

#ifdef GPU_HAS_FINE_PICTURE
/* The work of Display_ReadFine, for its threads. */
#define FINE_BANDS 16
static struct {
    DisplayPicture *picture;
    int sides, black, width;
} sFine;
static unsigned int sColors[0x10000]; /* also for a pixel with the mask bit */

static void ReadFineBand(int band)
{
    const int lines = sFine.picture->height, scale = sFine.picture->scale;
    int y, x;

    for (y = lines * band / FINE_BANDS; y < lines * (band + 1) / FINE_BANDS; y++) {
        const unsigned short *from = Gpu_FineRow(y) + (GPU_SIDE_MAX - sFine.sides) * scale;
        unsigned int *line = &sFine.picture->fine[(size_t)y * (size_t)sFine.picture->width];

        memset(line, 0, (size_t)sFine.black * sizeof(*line));
        line += sFine.black;
        for (x = 0; x < sFine.width; x++) {
            line[x] = sColors[from[x]];
        }
        memset(line + sFine.width, 0, (size_t)sFine.black * sizeof(*line));
    }
}

int Display_ReadFine(DisplayPicture *picture, int columns)
{
    const int scale = Gpu_FineScale();
    static int isReady;
    unsigned int x;

    picture->scale = scale;
    picture->width = (GPU_PICTURE_WIDTH + 2 * columns) * scale;
    picture->height = GPU_PICTURE_HEIGHT * scale;
    picture->card = Gpu_TakeFineTexture(picture->card);
    if (picture->card != NULL) {
        return 1;
    }
    if (Gpu_FineRow(0) == NULL || picture->fine == NULL) {
        return 0; /* the card stopped in this picture. The next one comes from the model */
    }
    for (x = 0; !isReady && x < 0x10000; x++) {
        sColors[x] = (unsigned int)ColorPart(x, 0) << 16 | (unsigned int)ColorPart(x, 1) << 8 | ColorPart(x, 2);
    }
    isReady = 1;
    sFine.picture = picture;
    sFine.sides = Gpu_Sides() < columns ? Gpu_Sides() : columns;
    sFine.black = (columns - sFine.sides) * scale;
    sFine.width = (GPU_PICTURE_WIDTH + 2 * sFine.sides) * scale;
    Gpu_Run(ReadFineBand, FINE_BANDS);
    return 1;
}
#endif

void Display_MakeFine(DisplayPicture *picture, int scale)
{
    picture->fine = calloc((size_t)(GPU_FINE_COLUMNS * scale) * (size_t)(GPU_PICTURE_HEIGHT * scale), sizeof(*picture->fine));
    if (picture->fine == NULL) {
        Platform_Stop("There is not sufficient memory for a picture of %d times the size.", scale);
    }
}

void Display_Shrink(const DisplayPicture *picture, DisplayPicture *small)
{
    const unsigned int scale = (unsigned int)picture->scale, count = scale * scale;
    unsigned int sum[DISPLAY_WIDTH_MAX][3];
    int x, y, i, row, column;

    small->scale = 1;
    small->fine = NULL;
    small->width = picture->width / picture->scale;
    small->height = picture->height / picture->scale;
    for (y = 0; y < small->height; y++) {
        memset(sum, 0, sizeof(sum));
        for (row = 0; row < picture->scale; row++) {
            const unsigned int *from = &picture->fine[(size_t)(y * picture->scale + row) * (size_t)picture->width];

            for (x = 0; x < small->width; x++) {
                for (column = 0; column < picture->scale; column++, from++) {
                    sum[x][0] += *from >> 16 & 0xFF;
                    sum[x][1] += *from >> 8 & 0xFF;
                    sum[x][2] += *from & 0xFF;
                }
            }
        }
        for (x = 0; x < small->width; x++) {
            for (i = 0; i < 3; i++) {
                small->pixels[y][x][i] = (unsigned char)((sum[x][i] + count / 2) / count);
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
    unsigned char line[GPU_FINE_COLUMNS * GPU_SCALE_MAX * 3]; /* wider than a picture of the VRAM */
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
        for (x = 0; x < picture->width && picture->scale > 1; x++) {
            unsigned int pixel = picture->fine[(size_t)y * (size_t)picture->width + (size_t)x];

            line[x * 3] = (unsigned char)pixel;
            line[x * 3 + 1] = (unsigned char)(pixel >> 8);
            line[x * 3 + 2] = (unsigned char)(pixel >> 16);
        }
        for (x = 0; x < picture->width && picture->scale <= 1; x++) {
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

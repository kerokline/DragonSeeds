/*
 * The sides of the field before the first battle (wide_field.h).
 *
 * The field there is a picture of 320 columns, DT/S0.DAT entry 9. It was made from the pictures of the arena of
 * the first battle, CD/BG/BG2.DAT: the backdrop (entry 3) from its column 96 and line 80, and the trees (entry 2)
 * from their column 180, at the line 86. So these pictures give the parts of the sides above the grass. The
 * grass has no wider picture: each side shows the grass next to it, mirrored.
 *
 * It reads the disc directly, not with LIBCD. So the clock and the memory of the game do not change.
 */
#include <stdlib.h>
#include <string.h>

#include "disc_image.h"
#include "platform.h"
#include "wide_field.h"

#define ARENA_FILE "\\CD\\BG\\BG2.DAT;1"
#define TREES 2
#define BACKDROP 3
#define STRIP_COLUMNS 512
#define TREES_LINES 80
#define TREES_BYTES (8 + 12 + 2 * 16 + 12 + STRIP_COLUMNS / 2 * TREES_LINES)
#define BACKDROP_BYTES (8 + 12 + 2 * 256 + 12 + STRIP_COLUMNS * FIELD_LINES)
#define PART_BYTES (BACKDROP_BYTES + 0x1000) /* a part can have more bytes after its picture */

#define BACKDROP_COLUMN 96
#define BACKDROP_LINE 80
#define TREES_COLUMN 180
#define TREES_LINE 86
#define GRASS_LINE 152

/* The places of Tim_LoadBackground: a picture with 8 bits for each pixel, and its palette. */
#define PICTURE_X 0x1C0
#define PALETTE_X 0x2C0
#define PALETTE_Y 0x1F0

#define RING_SIZE 4096
#define RING_START 0xFEE

typedef struct {
    unsigned char bytes[PART_BYTES];
    const unsigned char *palette, *pixels;
    int bits;
} Part;

static unsigned int Read32(const unsigned char *place)
{
    return place[0] | (unsigned int)place[1] << 8 | (unsigned int)place[2] << 16 | (unsigned int)place[3] << 24;
}

static unsigned short Read16(const unsigned char *place)
{
    return (unsigned short)(place[0] | place[1] << 8);
}

static void Check(int isGood)
{
    if (!isGood) {
        Platform_Stop("The file %s of the disc is not correct.", ARENA_FILE);
    }
}

static unsigned char *ReadFile(size_t *size)
{
    unsigned char sector[DISC_SECTOR_SIZE], *data;
    DiscFile file;
    size_t at;

    Check(Disc_FindFile(ARENA_FILE, &file));
    *size = file.size;
    data = malloc(*size + 1);
    Check(data != NULL);
    for (at = 0; at < *size; at += DISC_SECTOR_SIZE) {
        Disc_ReadSector(file.sector + (int)(at / DISC_SECTOR_SIZE), sector);
        memcpy(data + at, sector, *size - at < DISC_SECTOR_SIZE ? *size - at : DISC_SECTOR_SIZE);
    }
    return data;
}

/* The LZSS form of the game: the packed size, and then the stream (docs/battle-files.md). */
static size_t Unpack(const unsigned char *data, size_t size, size_t at, unsigned char *out, size_t room)
{
    unsigned char ring[RING_SIZE] = { 0 };
    size_t count = 0, end;
    unsigned int flags = 0, position = RING_START;

    Check(at + 4 <= size);
    end = at + 4 + Read32(data + at);
    at += 4;
    Check(end > at && end <= size);
    while (at < end) {
        int length = 1, i;
        unsigned int from = 0, literal;

        flags >>= 1;
        if (!(flags & 0x100)) {
            flags = data[at++] | 0xFF00u;
            if (at >= end) {
                break;
            }
        }
        literal = flags & 1;
        if (!literal) {
            if (at + 1 >= end) {
                break;
            }
            from = data[at] | (data[at + 1] & 0xF0u) << 4;
            length = (data[at + 1] & 0xF) + 3;
            at += 2;
        }
        for (i = 0; i < length; i++) {
            unsigned char byte = literal ? data[at++] : ring[(from + (unsigned int)i) % RING_SIZE];

            Check(count < room);
            out[count++] = byte;
            ring[position] = byte;
            position = (position + 1) % RING_SIZE;
        }
    }
    return count;
}

/* Unpack a picture of STRIP_COLUMNS x LINES with a palette. */
static void ReadPart(const unsigned char *data, size_t size, int index, int bits, int lines, Part *part)
{
    int colors = 1 << bits;
    const unsigned char *place;
    size_t count;

    Check(size >= 4 && Read32(data) > (unsigned int)index && size >= 8 + 4 * (size_t)index);
    count = Unpack(data, size, Read32(data + 4 + 4 * index), part->bytes, sizeof(part->bytes));
    Check(count >= (size_t)(bits == 4 ? TREES_BYTES : BACKDROP_BYTES) &&
          Read32(part->bytes + 4) == (bits == 4 ? 8u : 9u));
    place = part->bytes + 8;
    Check(Read32(place) == 12 + 2 * (unsigned int)colors);
    part->palette = place + 12;
    place += Read32(place);
    Check(Read16(place + 8) == STRIP_COLUMNS * bits / 16 && Read16(place + 10) == lines);
    part->pixels = place + 12;
    part->bits = bits;
}

/* The color of a pixel. 0 is a pixel that the game does not draw. */
static unsigned short PartColor(const Part *part, int column, int line)
{
    int index;

    column = (column + STRIP_COLUMNS) % STRIP_COLUMNS;
    if (part->bits == 4) {
        index = part->pixels[(line * STRIP_COLUMNS + column) / 2] >> column % 2 * 4 & 0xF;
    } else {
        index = part->pixels[line * STRIP_COLUMNS + column];
    }
    return Read16(part->palette + 2 * index);
}

static unsigned short PictureColor(int column, int line)
{
    unsigned int pair = gGpuVram[line][PICTURE_X + column / 2];

    return gGpuVram[PALETTE_Y][PALETTE_X + (column & 1 ? pair >> 8 : pair & 0xFF)];
}

void WideField_Make(unsigned short sides[FIELD_LINES][2 * GPU_SIDE_MAX], int columns)
{
    static Part trees, backdrop;
    unsigned char *data;
    size_t size;
    int line, i;

    if (columns > FIELD_SIDE_MAX) {
        Platform_Stop("The field has no picture for %d columns at each side.", columns);
    }
    data = ReadFile(&size);
    ReadPart(data, size, TREES, 4, TREES_LINES, &trees);
    ReadPart(data, size, BACKDROP, 8, FIELD_LINES, &backdrop);
    free(data);
    for (line = 0; line < FIELD_LINES; line++) {
        for (i = 0; i < 2 * columns; i++) {
            int x = i < columns ? i - columns : i - columns + GPU_PICTURE_WIDTH;
            unsigned short color = 0;

            if (line >= GRASS_LINE) {
                color = PictureColor(x < 0 ? -x : 2 * (GPU_PICTURE_WIDTH - 1) - x, line);
            } else {
                if (line >= TREES_LINE) {
                    color = PartColor(&trees, TREES_COLUMN + x, line - TREES_LINE);
                }
                if (color == 0) {
                    color = PartColor(&backdrop, BACKDROP_COLUMN + x, line + BACKDROP_LINE);
                }
            }
            sides[line][i] = color;
        }
    }
}

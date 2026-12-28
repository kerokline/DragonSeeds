/*
 * The software model of the PS1 GPU (gpu.h).
 *
 * The behavior of the commands is from public documents of the hardware (psx-spx,
 * "Graphics Processing Unit"). The rules that they do not have are from the comments
 * of PCSX-Redux, which name the measurements on a PS1: the start of a value on a line
 * of a triangle, the order of the two triangles of a quad, and the steps of a line.
 * The code here is our own. native/tests/picture_test.c compares the VRAM with the
 * VRAM of the emulator.
 *
 * The model has no texture cache: a picture that changes the VRAM and then draws
 * from the same place gets the new pixels at once.
 */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "gpu.h"
#include "platform.h"

unsigned short gGpuVram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
unsigned short gGpuSides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];
static int sSides;
static unsigned short sKept[GPU_KEPT_LINES][2 * GPU_SIDE_MAX];
static int sKeptSides; /* the columns at each side in sKept, 0 for none */
static int sShowsKept;

#define COMMAND_MAX 12 /* the words of the longest command that is ready */

/* A copy between the CPU and the VRAM. */
typedef struct {
    int x, y, width, height;
    int column, row; /* the next pixel */
    int left;        /* the pixels that are left */
} Transfer;

static GpuListener sListener;

/*
 * Only the GPU of the renderer has the fine picture (gpu.h). In the GPU of the game, sIsFine is the constant 0, so the
 * compiler leaves out that code. Each thread that draws a band of the fine picture has its own command and its own
 * settings.
 */
#ifdef GPU_HAS_FINE_PICTURE
#define GPU_THREAD __thread
static int sIsFine;
#else
#define GPU_THREAD
#define sIsFine 0
#endif

/* The command that waits for more words. */
static GPU_THREAD unsigned int sWords[COMMAND_MAX];
static int sWordCount;
static Transfer sToVram;
static Transfer sFromVram;
static unsigned int sAnswer;

/* The settings of the commands 0xE1 to 0xE6, with no command number. */
static GPU_THREAD unsigned int sMode;
static GPU_THREAD unsigned int sTextureWindow;
static GPU_THREAD unsigned int sAreaStart;
static GPU_THREAD unsigned int sAreaEnd;
static GPU_THREAD unsigned int sOffset;
static GPU_THREAD unsigned int sMask;

typedef struct {
    unsigned int mode, textureWindow, areaStart, areaEnd, offset, mask;
} Settings;

static Settings GetSettings(void)
{
    Settings settings = { sMode, sTextureWindow, sAreaStart, sAreaEnd, sOffset, sMask };

    return settings;
}

static void SetSettings(const Settings *settings)
{
    sMode = settings->mode;
    sTextureWindow = settings->textureWindow;
    sAreaStart = settings->areaStart;
    sAreaEnd = settings->areaEnd;
    sOffset = settings->offset;
    sMask = settings->mask;
}

/* The values of a reset. */
static const GpuDisplay sDisplayAtReset = { 0, 0, 0, 0x200, 0xC00, 0x10, 0x100, 0 };
static GpuDisplay sDisplay = { 0, 0, 0, 0x200, 0xC00, 0x10, 0x100, 0 };

/* The low 11 bits of VALUE, with their sign. */
static int Signed11(unsigned int value)
{
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

static unsigned short ColorTo15Bits(unsigned int color)
{
    return (unsigned short)((color >> 3 & 0x1F) | (color >> 11 & 0x1F) << 5 | (color >> 19 & 0x1F) << 10);
}

/* The VRAM has no edge: a place after the last column or line is at the start again. */
static unsigned short *VramPlace(int x, int y)
{
    return &gGpuVram[y & (GPU_VRAM_HEIGHT - 1)][x & (GPU_VRAM_WIDTH - 1)];
}

/* Write one pixel with the mask settings. */
static void PutPixel(unsigned short *place, unsigned int pixel)
{
    if ((sMask & 2) && (*place & 0x8000)) {
        return;
    }
    *place = (unsigned short)(pixel | (sMask & 1) << 15);
}

static unsigned int GetPixel(int x, int y)
{
    return *VramPlace(x, y);
}

/* 1 if the drawing area has the full width of the picture, and the picture has sides. */
static int HasSides(void)
{
    return sSides != 0 && (sAreaStart & 0x3FF) == 0 && (sAreaEnd & 0x3FF) == GPU_PICTURE_WIDTH - 1;
}

/* The column of a word of the drawing area. It is below 0 in the left side. */
static int AreaColumn(unsigned int word)
{
    return (int)(word & 0x3FF) - (sSides != 0 && (word & GPU_AREA_LEFT) ? 1024 : 0);
}

/* The place of a drawn pixel: in the VRAM, or in the sides. */
static unsigned short *DrawPlace(int x, int y)
{
    if ((x < 0 && (HasSides() || AreaColumn(sAreaStart) < 0)) || (x >= GPU_PICTURE_WIDTH && HasSides())) {
        return &gGpuSides[y & (GPU_VRAM_HEIGHT - 1)][x < 0 ? x + sSides : x - GPU_PICTURE_WIDTH + sSides];
    }
    return VramPlace(x, y);
}

/* ---- The pixels of a drawing command ---- */

#define COMMAND_RAW 0x01         /* the texture with no color */
#define COMMAND_TRANSPARENT 0x02
#define COMMAND_TEXTURE 0x04
#define COMMAND_QUAD 0x08        /* polygons only */
#define COMMAND_SHADED 0x10      /* polygons and lines only */

#define MODE_DITHER 0x200
#define MODE_FLIP 0x3000

/* How a command makes its pixels. */
typedef struct {
    int textured, raw, transparent, dither;
    unsigned int clut;
} Paint;

typedef struct {
    int x, y;
    int value[5]; /* red, green, blue, u, v */
} Vertex;

enum { VALUE_U = 3, VALUE_V = 4, VALUE_COUNT = 5 };

/* The pixels that a command can change. The end is in the area. */
typedef struct {
    int left, top, right, bottom;
} Area;

static Area DrawingArea(void)
{
    Area area;

    area.left = AreaColumn(sAreaStart);
    area.top = (int)(sAreaStart >> 10 & 0x1FF);
    area.right = AreaColumn(sAreaEnd);
    area.bottom = (int)(sAreaEnd >> 10 & 0x1FF);
    if (HasSides()) {
        area.left -= sSides;
        area.right += sSides;
    }
    return area;
}

/* ---- The fine picture (gpu.h) ---- */

#define FINE_COLUMNS_MAX (GPU_FINE_COLUMNS * GPU_SCALE_MAX)
static unsigned short *sFine[GPU_FINE_BUFFERS]; /* the pixels of each fine picture. Gpu_SetFineScale makes them */
static int sFineBuffer; /* the one that the commands draw in */
static int sScale = 1;  /* the pixels for each pixel of the PS1, in the two directions */
static int sFineLine; /* the line of the VRAM that the fine picture starts at */
static GPU_THREAD int sBandTop, sBandEnd; /* the lines of the VRAM that this thread draws */

/* The parts of a pixel, in 1/32, that Gpu_FinePlace put in the high 5 bits of HALF. */
static int FinePart(unsigned int half)
{
    return (int)((half >> 11 & 0x1F) ^ (half & 0x400 ? 0x1F : 0));
}

static unsigned int FineHalf(double value)
{
    int number = (int)(value * 32 + 32768.5) - 32768; /* to the nearest 1/32, also below 0 */
    unsigned int whole = (unsigned int)((number - (number & 31)) / 32) & 0x7FF;

    return whole | ((unsigned int)(number & 31) ^ (whole & 0x400 ? 0x1F : 0)) << 11;
}

unsigned int Gpu_FinePlace(double x, double y)
{
    return FineHalf(y) << 16 | FineHalf(x);
}

/* A place of a command, in pixels of the fine picture. Its line 0 is the line 0 of the VRAM. */
static void ReadFinePlace(unsigned int word, int *x, int *y)
{
    *x = (Signed11(word) + Signed11(sOffset)) * sScale + (FinePart(word) * sScale + 16) / 32;
    *y = (Signed11(word >> 16) + Signed11(sOffset >> 11)) * sScale + (FinePart(word >> 16) * sScale + 16) / 32;
}

/* The place of a pixel of the fine picture. X and Y must be in FineArea. */
static unsigned short *FinePlace(int x, int y)
{
    return &sFine[sFineBuffer][(size_t)(y - sFineLine * sScale) * (size_t)(GPU_FINE_COLUMNS * sScale) +
                               (size_t)(x + GPU_SIDE_MAX * sScale)];
}

static int AtLeast(int value, int low)
{
    return value < low ? low : value;
}

static int AtMost(int value, int high)
{
    return value > high ? high : value;
}

/* The drawing area, in pixels of the fine picture, and not more than this band. */
static Area FineArea(void)
{
    Area area = DrawingArea();

    area.left = AtLeast(area.left, -GPU_SIDE_MAX) * sScale;
    area.right = (AtMost(area.right, GPU_PICTURE_WIDTH + GPU_SIDE_MAX - 1) + 1) * sScale - 1;
    area.top = AtLeast(area.top, sBandTop) * sScale;
    area.bottom = AtMost(area.bottom + 1, sBandEnd) * sScale - 1;
    return area;
}

/* Give all pixels of the fine picture that are in one pixel of the VRAM the same color. */
static void FillFine(int x, int y, unsigned short color)
{
    int row, column;

    if (y < sBandTop || y >= sBandEnd) {
        return;
    }
    for (row = 0; row < sScale; row++) {
        unsigned short *place = FinePlace(x * sScale, y * sScale + row);

        for (column = 0; column < sScale; column++) {
            place[column] = color;
        }
    }
}

/* Command 0x02. It has steps of 16 pixels, and it uses no mask, no area and no
   offset. */
static void Fill(void)
{
    unsigned short color = ColorTo15Bits(sWords[0]);
    int x = (int)(sWords[1] & 0x3F0);
    int y = (int)(sWords[1] >> 16 & 0x1FF);
    int width = (int)(((sWords[2] & 0x3FF) + 0xF) & ~0xFu);
    int height = (int)(sWords[2] >> 16 & 0x1FF);
    int keptStart = sKeptSides - sSides;
    int row, column;

    if (sIsFine) {
        for (row = 0; row < height; row++) {
            for (column = 0; column < width && x + column < GPU_PICTURE_WIDTH; column++) {
                FillFine(x + column, y + row, color);
            }
            for (column = 0; x == 0 && width == GPU_PICTURE_WIDTH && column < 2 * sSides; column++) {
                FillFine(column < sSides ? column - sSides : column - sSides + GPU_PICTURE_WIDTH, y + row,
                         sShowsKept && sKeptSides >= sSides && row < GPU_KEPT_LINES ? sKept[row][keptStart + column] : color);
            }
        }
        return;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            *VramPlace(x + column, y + row) = color;
        }
        /* A fill of the full width clears the sides too. */
        for (column = 0; x == 0 && width == GPU_PICTURE_WIDTH && column < 2 * sSides; column++) {
            gGpuSides[(y + row) & (GPU_VRAM_HEIGHT - 1)][column] =
                sShowsKept && sKeptSides >= sSides && row < GPU_KEPT_LINES ? sKept[row][keptStart + column] : color;
        }
    }
}

/* A place with the drawing offset. */
static void ReadPlace(unsigned int word, int *x, int *y)
{
    *x = Signed11(word) + Signed11(sOffset);
    *y = Signed11(word >> 16) + Signed11(sOffset >> 11);
    if (*x < -0x400 || *y < -0x400) {
        /* The PS1 has 11 bits for this sum, so the place comes back at the other side. */
        Platform_Stop("The game drew at the place (%d, %d). The native build does not have places below -1024.",
                      *x, *y);
    }
}

static void ReadColor(unsigned int word, int color[3])
{
    color[0] = (int)(word & 0xFF);
    color[1] = (int)(word >> 8 & 0xFF);
    color[2] = (int)(word >> 16 & 0xFF);
}

/* The pixel of the texture at (U, V), with the texture page of the mode. */
static unsigned int ReadTexture(int u, int v, unsigned int clut)
{
    unsigned int maskU = (sTextureWindow & 0x1F) << 3, maskV = (sTextureWindow >> 5 & 0x1F) << 3;
    unsigned int column = ((unsigned int)u & 0xFF & ~maskU) | ((sTextureWindow >> 10 & 0x1F) << 3 & maskU);
    unsigned int line = ((unsigned int)v & 0xFF & ~maskV) | ((sTextureWindow >> 15 & 0x1F) << 3 & maskV);
    int x = (int)(sMode & 0xF) * 64;
    int y = (int)((sMode >> 4 & 1) * 256 + line);
    unsigned int index;

    switch (sMode >> 7 & 3) {
    case 0: index = GetPixel(x + (int)(column >> 2), y) >> (column & 3) * 4 & 0xF; break;
    case 1: index = GetPixel(x + (int)(column >> 1), y) >> (column & 1) * 8 & 0xFF; break;
    default: return GetPixel(x + (int)column, y);
    }
    return GetPixel((int)((clut & 0x3F) * 16 + index), (int)(clut >> 6 & 0x1FF));
}

/* Mix a color of 5 bits with the color that is in the VRAM. */
static int Mix(int back, int front)
{
    int result;

    switch (sMode >> 5 & 3) {
    case 0: return (back + front) / 2;
    case 1: result = back + front; break;
    case 2: result = back - front; break;
    default: result = back + front / 4; break;
    }
    return result < 0 ? 0 : result > 31 ? 31 : result;
}

enum { NO_PIXEL, FULL_PIXEL, MIXED_PIXEL };

static const signed char kDither[4][4] = { { -4, 0, -3, 1 }, { 2, -2, 3, -1 }, { -3, 1, -4, 0 }, { 3, -1, 2, -2 } };

/* The color of one pixel, before it mixes with the one that is there. The color has 8 bits, and the last step
   drops 3 of them. The pattern of the dither makes that loss less visible. */
static inline int ShadeTexel(int dither, const int color[3], unsigned int texel, const Paint *paint, unsigned int *pixel)
{
    int i;

    if (paint->textured) {
        if (texel == 0) {
            return NO_PIXEL;
        }
    }
    if (paint->textured && paint->raw && !paint->dither) {
        *pixel = texel;
        return paint->transparent && (texel & 0x8000) ? MIXED_PIXEL : FULL_PIXEL;
    }
    *pixel = texel & 0x8000;
    for (i = 0; i < 3; i++) {
        int part = color[i];

        if (paint->textured) {
            int own = (int)(texel >> i * 5 & 0x1F);

            part = paint->raw ? own << 3 : own * color[i] >> 4;
        }
        if (paint->dither) {
            part += dither;
        }
        part = (part < 0 ? 0 : part > 0xFF ? 0xFF : part) >> 3;
        *pixel |= (unsigned int)part << i * 5;
    }
    return paint->transparent && (!paint->textured || (texel & 0x8000)) ? MIXED_PIXEL : FULL_PIXEL;
}

static inline int ShadePixel(int dither, const int color[3], int u, int v, const Paint *paint, unsigned int *pixel)
{
    return ShadeTexel(dither, color, paint->textured ? ReadTexture(u, v, paint->clut) : 0, paint, pixel);
}

static inline void PutShaded(unsigned short *place, int kind, unsigned int pixel)
{
    if (kind == MIXED_PIXEL) {
        unsigned int back = *place, mixed = pixel & 0x8000;
        int i;

        for (i = 0; i < 15; i += 5) {
            mixed |= (unsigned int)Mix((int)(back >> i & 0x1F), (int)(pixel >> i & 0x1F)) << i;
        }
        pixel = mixed;
    }
    PutPixel(place, pixel);
}

static void DrawPixel(int x, int y, const int color[3], int u, int v, const Paint *paint)
{
    unsigned int pixel;
    int kind = ShadePixel(kDither[y & 3][x & 3], color, u, v, paint, &pixel);
    int row, column;

    if (kind == NO_PIXEL) {
        return;
    }
    if (!sIsFine) {
        PutShaded(DrawPlace(x, y), kind, pixel);
        return;
    }
    /* A line. Its pixels are as large as on the PS1. */
    for (row = 0; row < sScale && y >= sBandTop && y < sBandEnd; row++) {
        for (column = 0; column < sScale; column++) {
            PutShaded(FinePlace(x * sScale + column, y * sScale + row), kind, pixel);
        }
    }
}

/* ---- The rectangles: 0x60 to 0x7F ---- */

#define TEXEL_ROOM 12 /* KeepTexel writes steps of 4 pixels, so it can write after the end of the row */

/* A row of the fine picture. The two masks are 0 or 0xFFFF for each pixel. */
typedef struct FineRow {
    unsigned short pixel[FINE_COLUMNS_MAX + TEXEL_ROOM];
    unsigned short shown[FINE_COLUMNS_MAX + TEXEL_ROOM];
    unsigned short mixed[FINE_COLUMNS_MAX + TEXEL_ROOM];
    int isFull;   /* no pixel has a hole, and no pixel mixes */
    int hasMixed;
} FineRow;

static GPU_THREAD FineRow sRow;

static inline void KeepInRow(int place, int kind, unsigned int pixel)
{
    sRow.pixel[place] = (unsigned short)pixel;
    sRow.shown[place] = kind == NO_PIXEL ? 0 : 0xFFFF;
    sRow.mixed[place] = kind == MIXED_PIXEL ? 0xFFFF : 0;
    sRow.isFull &= kind == FULL_PIXEL;
    sRow.hasMixed |= kind == MIXED_PIXEL;
}

/* The same for the pixels of a texel, sScale of them. It writes steps of 4 pixels, and the next texel writes over the rest. */
static inline void KeepTexel(int place, int kind, unsigned int pixel)
{
    const unsigned long long all = 0x0001000100010001ull;
    unsigned long long pixels = (pixel & 0xFFFF) * all, shown = kind == NO_PIXEL ? 0 : ~0ull;
    unsigned long long mixed = kind == MIXED_PIXEL ? ~0ull : 0;
    int i;

    for (i = 0; i < sScale; i += 4) {
        memcpy(&sRow.pixel[place + i], &pixels, sizeof(pixels));
        memcpy(&sRow.shown[place + i], &shown, sizeof(shown));
        memcpy(&sRow.mixed[place + i], &mixed, sizeof(mixed));
    }
    sRow.isFull &= kind == FULL_PIXEL;
    sRow.hasMixed |= kind == MIXED_PIXEL;
}

_Static_assert(TEXEL_ROOM >= GPU_SCALE_MAX, "KeepTexel can write TEXEL_ROOM pixels");

/* The same result as Mix, with MODE as a constant and no branch. So the compiler can do many pixels at a time. */
static inline unsigned short MixInRow(unsigned short back, unsigned short front, int mode)
{
    unsigned short mixed = front & 0x8000;
    int i;

    if (mode == 0) {
        /* The mask drops the low bit of each color, so it does not go into the color below. */
        return (unsigned short)(mixed | ((back & front & 0x7FFF) + (((back ^ front) & 0x7BDE) >> 1)));
    }
    for (i = 0; i < 15; i += 5) {
        short one = (short)(back >> i & 0x1F), other = (short)(front >> i & 0x1F);
        short sum = (short)(mode == 1 ? one + other : mode == 2 ? one - other : one + other / 4);

        sum = sum < 0 ? 0 : sum;
        sum = sum > 31 ? 31 : sum;
        mixed |= (unsigned short)(sum << i);
    }
    return mixed;
}

static inline void PutRowInMode(unsigned short *place, int count, int mode)
{
    const unsigned short test = sMask & 2 ? 0x8000 : 0, set = (unsigned short)((sMask & 1) << 15);
    int i;

    for (i = 0; i < count; i++) {
        unsigned short back = place[i], front = sRow.pixel[i], shown = back & test ? 0 : sRow.shown[i];

        if (mode >= 0) {
            front = (unsigned short)((front & ~sRow.mixed[i]) | (MixInRow(back, front, mode) & sRow.mixed[i]));
        }
        place[i] = (unsigned short)((back & ~shown) | ((front | set) & shown));
    }
}

/* Put the first COUNT pixels of the row at PLACE. */
static void PutRow(unsigned short *place, int count)
{
    if (sRow.isFull && sMask == 0) {
        memcpy(place, sRow.pixel, (size_t)count * sizeof(*place));
        return;
    }
    if (!sRow.hasMixed) {
        PutRowInMode(place, count, -1);
        return;
    }
    switch (sMode >> 5 & 3) {
    case 0: PutRowInMode(place, count, 0); break;
    case 1: PutRowInMode(place, count, 1); break;
    case 2: PutRowInMode(place, count, 2); break;
    default: PutRowInMode(place, count, 3); break;
    }
}

/* Each pixel of the texture is sScale pixels wide and high, so a rectangle at a full pixel looks as on the PS1. */
static void FineRectangle(int left, int top, int width, int height, const int color[3], unsigned int texture,
                          const Paint *paint)
{
    Area area = FineArea();
    int first = AtLeast(left, area.left), end = AtMost(left + width * sScale, area.right + 1);
    int bottom = AtMost(top + height * sScale, area.bottom + 1);
    int row = -1, x, y;

    if (first >= end) {
        return;
    }
    for (y = AtLeast(top, area.top); y < bottom; y++) {
        if ((y - top) / sScale != row && (row < 0 || paint->textured)) {
            int column = (first - left) / sScale;

            row = (y - top) / sScale;
            sRow.isFull = 1;
            sRow.hasMixed = 0;
            for (x = first; x < end; column++) {
                const int next = AtMost(left + (column + 1) * sScale, end);
                unsigned int pixel = 0;
                int kind = ShadePixel(0, color, (int)(texture & 0xFF) + column, (int)(texture >> 8 & 0xFF) + row,
                                      paint, &pixel);

                if (next - x == sScale) {
                    KeepTexel(x - first, kind, pixel);
                    x = next;
                }
                for (; x < next; x++) {
                    KeepInRow(x - first, kind, pixel);
                }
            }
        }
        PutRow(FinePlace(first, y), end - first);
    }
}

static void Rectangle(void)
{
    static const int sizes[] = { 0, 1, 8, 16 }; /* 0: the command has a size */
    unsigned int command = sWords[0] >> 24;
    int size = sizes[command >> 3 & 3];
    unsigned int texture = sWords[2];
    Paint paint = { 0 };
    Area area = DrawingArea();
    int color[3];
    int left, top, width, height, x, y, fineLeft, fineTop;

    paint.textured = (command & COMMAND_TEXTURE) != 0;
    paint.raw = (command & COMMAND_RAW) != 0;
    paint.transparent = (command & COMMAND_TRANSPARENT) != 0;
    paint.clut = texture >> 16;
    if (paint.textured && (sMode & MODE_FLIP) != 0) {
        Platform_Stop("The game drew a sprite that is reversed by the GPU. The native build does not have this.");
    }
    ReadColor(sWords[0], color);
    ReadPlace(sWords[1], &left, &top);
    ReadFinePlace(sWords[1], &fineLeft, &fineTop);
    width = height = size;
    if (size == 0) {
        unsigned int word = sWords[paint.textured ? 3 : 2];

        width = (int)(word & 0x3FF);
        height = (int)(word >> 16 & 0x1FF);
    }
    /* A box over all of the picture is a fade, a flash or a dim picture. It is over the sides too. */
    if (HasSides() && !paint.textured && left <= 0 && left + width >= GPU_PICTURE_WIDTH && top <= area.top &&
        top + height > area.bottom) {
        left = area.left;
        width = area.right + 1 - left;
        fineLeft = left * sScale;
    }
    if (sIsFine) {
        /* 0x80 is the color that does not change a texture. */
        paint.raw |= paint.textured && color[0] == 0x80 && color[1] == 0x80 && color[2] == 0x80;
        FineRectangle(fineLeft, fineTop, width, height, color, texture, &paint);
        return;
    }
    for (y = top < area.top ? area.top : top; y < top + height && y <= area.bottom; y++) {
        for (x = left < area.left ? area.left : left; x < left + width && x <= area.right; x++) {
            DrawPixel(x, y, color, (int)(texture & 0xFF) + x - left, (int)(texture >> 8 & 0xFF) + y - top, &paint);
        }
    }
}

/* ---- The polygons: 0x20 to 0x3F ---- */

/* The values between the points have 16 bits after the point. */
#define ONE 0x10000

/* A / B, to the next number up. B is more than 0. */
static int DivideUp(int a, int b)
{
    return a >= 0 ? (a + b - 1) / b : -(-a / b);
}

/* Distances that the GPU cannot draw. */
static int IsTooLarge(const Vertex *a, const Vertex *b)
{
    int x = a->x - b->x, y = a->y - b->y;

    return x > 0x3FF || x < -0x3FF || y > 0x1FF || y < -0x1FF;
}

/* The first column at the line Y that is not left of the edge from A to B. A is above
   B. A polygon has the pixels on its left edge, and not those on its right edge. */
static int EdgeColumn(const Vertex *a, const Vertex *b, int y)
{
    return a->x + DivideUp((b->x - a->x) * (y - a->y), b->y - a->y);
}

/*
 * Each value of a pixel is linear. The GPU starts at the left edge of the line, adds
 * the change for one pixel, and rounds to the nearest number. The first number of the
 * line and that change lose the bits after the 16th. For a place in the texture, the
 * change for one line loses them too.
 */
static void Triangle(const Vertex *a, const Vertex *b, const Vertex *c, const Paint *paint)
{
    const Vertex *corner[3] = { a, b, c };
    Area area = DrawingArea();
    long long step[VALUE_COUNT];
    int size, y, i;

    if (IsTooLarge(a, b) || IsTooLarge(b, c) || IsTooLarge(c, a)) {
        return;
    }
    /* From the top to the bottom. */
    for (i = 0; i < 3; i++) {
        int upper = i == 1 ? 1 : 0;

        if (corner[upper]->y > corner[upper + 1]->y) {
            const Vertex *other = corner[upper];

            corner[upper] = corner[upper + 1];
            corner[upper + 1] = other;
        }
    }
    a = corner[0];
    b = corner[1];
    c = corner[2];
    /* Two times the size. It is less than 0 if B is left of the edge from A to C. */
    size = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (size == 0) {
        return;
    }
    for (i = 0; i < VALUE_COUNT; i++) {
        long long change = (long long)(b->value[i] - a->value[i]) * (c->y - a->y) -
                           (long long)(c->value[i] - a->value[i]) * (b->y - a->y);

        step[i] = change * ONE / size;
    }

    for (y = a->y < area.top ? area.top : a->y; y < c->y && y <= area.bottom; y++) {
        const Vertex *from = y < b->y ? a : b, *to = y < b->y ? b : c; /* the edge with B */
        const Vertex *leftFrom = size < 0 ? from : a, *leftTo = size < 0 ? to : c;
        int first = EdgeColumn(leftFrom, leftTo, y);
        int end = size < 0 ? EdgeColumn(a, c, y) : EdgeColumn(from, to, y);
        int row = y - leftFrom->y, rows = leftTo->y - leftFrom->y;
        long long edge = (long long)leftFrom->x * ONE + (long long)(leftTo->x - leftFrom->x) * ONE * row / rows;
        long long start[VALUE_COUNT];
        int x;

        for (i = 0; i < VALUE_COUNT; i++) {
            long long change = (long long)(leftTo->value[i] - leftFrom->value[i]) * ONE;

            change = i < VALUE_U ? change * row / rows : change / rows * row;
            start[i] = leftFrom->value[i] * ONE + change + ONE / 2 + (((long long)first * ONE - edge) * step[i] >> 16);
        }
        for (x = first < area.left ? area.left : first; x < end && x <= area.right; x++) {
            int value[VALUE_COUNT];

            for (i = 0; i < VALUE_COUNT; i++) {
                value[i] = (int)((start[i] + step[i] * (x - first)) >> 16);
            }
            DrawPixel(x, y, value, value[VALUE_U], value[VALUE_V], paint);
        }
    }
}

#define MOST_STEP (64 * ONE) /* a value in ShadeRow has 32 bits. A larger step is only in a very thin triangle */

/* The pattern of the dither for a row of the fine picture. It follows the pixels of the PS1. */
static short sDitherRows[4][FINE_COLUMNS_MAX + 4 * GPU_SCALE_MAX];
static const short sNoDither[FINE_COLUMNS_MAX];

static const short *DitherRow(int x, int y, const Paint *paint)
{
    return paint->dither ? &sDitherRows[y / sScale & 3][(x + GPU_SIDE_MAX * sScale) % (4 * sScale)] : sNoDither;
}

/* Shade COUNT pixels with no texture, from the column X of the fine picture. The result is the one of ShadePixel,
   but the compiler can do many pixels at a time. */
static void ShadeRow(int x, int y, int count, const long long value[3], const long long step[3], const Paint *paint)
{
    const short *dither = DitherRow(x, y, paint);
    int i, n;

    memset(sRow.pixel, 0, (size_t)count * sizeof(sRow.pixel[0]));
    for (i = 0; i < 3; i++) {
        const int start = (int)value[i], move = (int)step[i];

        for (n = 0; n < count; n++) {
            int part = (start + move * n) >> 16;

            part = part < 0 ? 0 : part;
            part = part > 0xFF ? 0xFF : part;
            part += dither[n];
            part = part < 0 ? 0 : part;
            part = part > 0xFF ? 0xFF : part;
            sRow.pixel[n] |= (unsigned short)(part >> 3 << i * 5);
        }
    }
    memset(sRow.shown, 0xFF, (size_t)count * sizeof(sRow.shown[0]));
    memset(sRow.mixed, paint->transparent ? 0xFF : 0, (size_t)count * sizeof(sRow.mixed[0]));
    sRow.isFull = !paint->transparent;
    sRow.hasMixed = paint->transparent;
}

/*
 * The texels that a fine triangle can show. The PS1 does not draw the right and the lower edge, so the largest place in the
 * texture is the first texel after the part. A fine pixel is so near to the edge that it can round to that texel, or to the one
 * before the part. Then a line of another picture shows, for example between the squares of the floor. A part that is
 * turned over goes from its last texel down, so it keeps that one.
 */
static void TexelLimits(const Vertex *const corner[3], const double stepX[], const double stepY[], int least[], int most[])
{
    int i;

    for (i = 0; i < VALUE_COUNT; i++) {
        int low = AtMost(AtMost(corner[0]->value[i], corner[1]->value[i]), corner[2]->value[i]);
        int high = AtLeast(AtLeast(corner[0]->value[i], corner[1]->value[i]), corner[2]->value[i]);
        int isTurned = (stepX[i] == 0 && stepY[i] < 0) || (stepY[i] == 0 && stepX[i] < 0);

        least[i] = 0;
        most[i] = 0xFF;
        if (i >= VALUE_U && sScale > 1) {
            least[i] = low;
            most[i] = high > low && !isTurned ? high - 1 : high;
        }
    }
}

/*
 * The same triangle with sScale pixels for each pixel. The middle of a pixel of the PS1 has the values that the
 * PS1 gives this pixel. So a picture with its full size looks as on the PS1.
 */
static void FineTriangle(const Vertex *a, const Vertex *b, const Vertex *c, const Paint *paint)
{
    const Vertex *corner[3] = { a, b, c };
    Area area = FineArea();
    double stepX[VALUE_COUNT], stepY[VALUE_COUNT], size;
    int least[VALUE_COUNT], most[VALUE_COUNT];
    int hasRows = !paint->textured, y, i;

    for (i = 0; i < 3; i++) {
        const Vertex *other = corner[(i + 1) % 3];

        if (abs(corner[i]->x - other->x) > 0x3FF * sScale || abs(corner[i]->y - other->y) > 0x1FF * sScale) {
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        int upper = i == 1 ? 1 : 0;

        if (corner[upper]->y > corner[upper + 1]->y) {
            const Vertex *other = corner[upper];

            corner[upper] = corner[upper + 1];
            corner[upper + 1] = other;
        }
    }
    a = corner[0];
    b = corner[1];
    c = corner[2];
    size = (double)(b->x - a->x) * (c->y - a->y) - (double)(c->x - a->x) * (b->y - a->y);
    if (size == 0) {
        return;
    }
    for (i = 0; i < VALUE_COUNT; i++) {
        double ab = b->value[i] - a->value[i], ac = c->value[i] - a->value[i];

        stepX[i] = (ab * (c->y - a->y) - ac * (b->y - a->y)) / size * ONE;
        stepY[i] = (ac * (b->x - a->x) - ab * (c->x - a->x)) / size * ONE;
        hasRows &= stepX[i] < MOST_STEP && stepX[i] > -MOST_STEP;
    }
    TexelLimits(corner, stepX, stepY, least, most);
    for (y = AtLeast(a->y, area.top); y < c->y && y <= area.bottom; y++) {
        const Vertex *from = y < b->y ? a : b, *to = y < b->y ? b : c;
        int side = EdgeColumn(from, to, y), other = EdgeColumn(a, c, y);
        int x = AtLeast(size < 0 ? side : other, area.left), end = AtMost(size < 0 ? other : side, area.right + 1);
        const double middle = (sScale - 1) / 2.0;
        const short *dither = DitherRow(x, y, paint);
        unsigned int texel = 0;
        int lastU = -1, lastV = -1; /* many pixels in a row have the same texel */
        int first = x;
        long long value[VALUE_COUNT], step[VALUE_COUNT];

        if (x >= end) {
            continue;
        }
        sRow.isFull = 1;
        sRow.hasMixed = 0;

        for (i = 0; i < VALUE_COUNT; i++) {
            value[i] = (long long)(a->value[i] * (double)ONE + ONE / 2 + stepX[i] * (x - a->x - middle) +
                                   stepY[i] * (y - a->y - middle));
            step[i] = (long long)stepX[i];
        }
        if (hasRows && value[0] == (int)value[0] && value[1] == (int)value[1] && value[2] == (int)value[2]) {
            ShadeRow(x, y, end - x, value, step, paint);
            x = end;
        }
        for (; x < end; x++) {
            int now[VALUE_COUNT], kind;
            unsigned int pixel;

            for (i = 0; i < VALUE_COUNT; i++) {
                now[i] = AtMost(AtLeast((int)(value[i] >> 16), least[i]), most[i]);
                value[i] += step[i];
            }
            pixel = 0;
            if (paint->textured && (now[VALUE_U] != lastU || now[VALUE_V] != lastV)) {
                lastU = now[VALUE_U];
                lastV = now[VALUE_V];
                texel = ReadTexture(lastU, lastV, paint->clut);
            }
            kind = ShadeTexel(dither[x - first], now, texel, paint, &pixel);
            KeepInRow(x - first, kind, pixel);
        }
        PutRow(FinePlace(first, y), end - first);
    }
}

/* The mode after a polygon with a texture. Its second corner has the texture page, which stays for the next sprites. */
static unsigned int PolygonMode(unsigned int mode, const unsigned int *words)
{
    unsigned int page = words[words[0] >> 24 & COMMAND_SHADED ? 5 : 4];

    return (mode & ~0x9FFu) | (page >> 16 & 0x9FF);
}

static void Polygon(void)
{
    unsigned int command = sWords[0] >> 24;
    int count = command & COMMAND_QUAD ? 4 : 3;
    const unsigned int *word = &sWords[1];
    Vertex corner[4];
    Paint paint = { 0 };
    int i;

    paint.textured = (command & COMMAND_TEXTURE) != 0;
    paint.raw = (command & COMMAND_RAW) != 0;
    paint.transparent = (command & COMMAND_TRANSPARENT) != 0;
    for (i = 0; i < count; i++) {
        unsigned int texture;

        ReadColor(i > 0 && (command & COMMAND_SHADED) ? *word++ : sWords[0], corner[i].value);
        (sIsFine ? ReadFinePlace : ReadPlace)(*word++, &corner[i].x, &corner[i].y);
        texture = paint.textured ? *word++ : 0;
        corner[i].value[VALUE_U] = (int)(texture & 0xFF);
        corner[i].value[VALUE_V] = (int)(texture >> 8 & 0xFF);
        if (i == 0) {
            paint.clut = texture >> 16;
        } else if (i == 1 && paint.textured) {
            /* The texture page stays for the next sprites, also if the polygon is too large. */
            sMode = PolygonMode(sMode, sWords);
        }
    }
    paint.dither = (sMode & MODE_DITHER) != 0 && (paint.textured ? !paint.raw : (command & COMMAND_SHADED) != 0);
    if (count == 4) {
        (sIsFine ? FineTriangle : Triangle)(&corner[1], &corner[3], &corner[2], &paint);
    }
    (sIsFine ? FineTriangle : Triangle)(&corner[0], &corner[1], &corner[2], &paint);
}

/* ---- The lines: 0x40 to 0x47, and 0x50 to 0x57 ---- */

/*
 * A line has one pixel for each step of its longer side, and both ends. A line that is
 * more flat than high is half a step ahead on its shorter side. This is from the
 * measurements that PCSX-Redux names.
 */
static void Line(void)
{
    unsigned int command = sWords[0] >> 24;
    int shaded = (command & COMMAND_SHADED) != 0;
    Vertex from, to;
    Paint paint = { 0 };
    Area area = DrawingArea();
    int width, height, high, steps, down, i, k;

    paint.transparent = (command & COMMAND_TRANSPARENT) != 0;
    paint.dither = (sMode & MODE_DITHER) != 0;
    ReadColor(sWords[0], from.value);
    ReadColor(sWords[shaded ? 2 : 0], to.value);
    ReadPlace(sWords[1], &from.x, &from.y);
    ReadPlace(sWords[shaded ? 3 : 2], &to.x, &to.y);
    if (IsTooLarge(&from, &to)) {
        return;
    }
    if (to.x < from.x || (to.x == from.x && to.y < from.y)) {
        Vertex other = from;

        from = to;
        to = other;
    }
    width = to.x - from.x;
    down = to.y < from.y ? -1 : 1;
    height = (to.y - from.y) * down;
    high = height > width;
    steps = high ? height : width;
    for (k = 0; k <= steps; k++) {
        int side = steps == 0 ? 0
                   : high     ? DivideUp(2 * k * width - height, 2 * height)
                              : DivideUp((2 * k + 1) * height - width, 2 * width);
        int x = from.x + (high ? side : k);
        int y = from.y + (high ? k : side) * down;
        int color[3];

        for (i = 0; i < 3; i++) {
            int change = (to.value[i] - from.value[i]) * ONE;

            color[i] = from.value[i];
            if (steps != 0) {
                color[i] = (from.value[i] * ONE + (int)((long long)change * k / steps)) >> 16;
            }
        }
        if (x >= area.left && x <= area.right && y >= area.top && y <= area.bottom) {
            DrawPixel(x, y, color, 0, 0, &paint);
        }
    }
}

/* ---- The copies ---- */

/* The place and the size of a copy. The size 0 is the largest size. */
static Transfer MakeTransfer(unsigned int place, unsigned int size)
{
    Transfer transfer;

    transfer.x = (int)(place & 0x3FF);
    transfer.y = (int)(place >> 16 & 0x1FF);
    transfer.width = (int)(((size & 0xFFFF) - 1) & 0x3FF) + 1;
    transfer.height = (int)(((size >> 16) - 1) & 0x1FF) + 1;
    transfer.column = 0;
    transfer.row = 0;
    transfer.left = transfer.width * transfer.height;
    return transfer;
}

/* Go to the next pixel. */
static void NextPixel(Transfer *transfer)
{
    transfer->left--;
    transfer->column++;
    if (transfer->column == transfer->width) {
        transfer->column = 0;
        transfer->row++;
    }
}

/* Command 0x80. The pixels go one after the other, from the left and the top. A
   copy to a place that overlaps its source is not checked against a PS1. */
static void CopyInVram(void)
{
    Transfer from = MakeTransfer(sWords[1], sWords[3]);
    Transfer to = MakeTransfer(sWords[2], sWords[3]);

    while (from.left > 0) {
        PutPixel(VramPlace(to.x + from.column, to.y + from.row), GetPixel(from.x + from.column, from.y + from.row));
        NextPixel(&from);
    }
}

static void WriteTransfer(unsigned int word)
{
    int half;

    /* The last word has one pixel that is not used if the count is odd. */
    for (half = 0; half < 2 && sToVram.left > 0; half++) {
        PutPixel(VramPlace(sToVram.x + sToVram.column, sToVram.y + sToVram.row), word >> half * 16 & 0xFFFF);
        NextPixel(&sToVram);
    }
}

/* The number of words of a command. */
static int CommandLength(unsigned int command)
{
    int textured = (command & COMMAND_TEXTURE) != 0, shaded = (command & COMMAND_SHADED) != 0;

    if (command >= 0x20 && command < 0x40) {
        int count = command & COMMAND_QUAD ? 4 : 3;

        return 1 + count * (1 + textured) + (shaded ? count - 1 : 0);
    }
    if (command >= 0x40 && command < 0x60 && !(command & COMMAND_QUAD)) {
        return shaded ? 4 : 3; /* the bit 0x08 gives a list of lines here: not ready */
    }
    if (command >= 0x60 && command < 0x80) {
        return 2 + textured + ((command & 0x18) == 0);
    }
    switch (command) {
    case 0x00: /* nothing */
    case 0x01: /* clear the texture cache: the model has no cache */
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE6:
        return 1;
    case 0x02:
    case 0xA0:
    case 0xC0:
        return 3;
    case 0x80:
        return 4;
    default:
        Platform_Stop("The game sent the command 0x%02X to the GPU. "
                      "The native build does not have this command yet.", command);
    }
}

static void RunCommand(void)
{
    unsigned int value = sWords[0] & 0xFFFFFF;

    switch (sWords[0] >> 29) {
    case 1: Polygon(); return;
    case 2: Line(); return;
    case 3: Rectangle(); return;
    default: break;
    }

    switch (sWords[0] >> 24) {
    case 0x02: Fill(); break;
    case 0x80: CopyInVram(); break;
    case 0xA0: sToVram = MakeTransfer(sWords[1], sWords[2]); break;
    case 0xC0: sFromVram = MakeTransfer(sWords[1], sWords[2]); break;
    case 0xE1: sMode = value & 0x3FFF; break;
    case 0xE2: sTextureWindow = value & 0xFFFFF; break;
    case 0xE3: sAreaStart = value & 0xFFFFF; break;
    case 0xE4: sAreaEnd = value & 0xFFFFF; break;
    case 0xE5: sOffset = value & 0x3FFFFF; break;
    case 0xE6: sMask = value & 3; break;
    default: break;
    }
}

/*
 * The commands of the fine picture wait in sFineWords. Then each band runs all of them, and it draws only its lines.
 * The bands do not write in the VRAM, so they can run at the same time.
 */
#define FINE_BANDS 16
#define FINE_WORDS_MAX 0x40000

static GpuRunner sRunner;
static unsigned int sFineWords[FINE_WORDS_MAX];
static int sFineWordCount;
static Settings sFineStart, sFineEnd;

void Gpu_SetRunner(GpuRunner runner)
{
    sRunner = runner;
}

void Gpu_Run(void (*work)(int number), int count)
{
    int i;

    if (sRunner != NULL) {
        sRunner(work, count);
        return;
    }
    for (i = 0; i < count; i++) {
        work(i);
    }
}

static void SetBand(int band)
{
    sBandTop = sFineLine + GPU_PICTURE_HEIGHT * band / FINE_BANDS;
    sBandEnd = sFineLine + GPU_PICTURE_HEIGHT * (band + 1) / FINE_BANDS;
}

static void DrawBand(int band)
{
    int i = 0, length;

    SetBand(band);
    SetSettings(&sFineStart);
    while (i < sFineWordCount) {
        length = CommandLength(sFineWords[i] >> 24);
        memcpy(sWords, &sFineWords[i], (size_t)length * sizeof(sWords[0]));
        RunCommand();
        i += length;
    }
    if (band == 0) {
        sFineEnd = GetSettings();
    }
}

static const GpuFineDrawer *sDrawer;
static int sHasDrawer; /* for this picture */

/* The settings after the commands in sFineWords. A drawer has these commands, so nothing draws here. */
static void FollowFineWords(void)
{
    int i = 0;

    while (i < sFineWordCount) {
        const unsigned int *words = &sFineWords[i], command = words[0] >> 24;

        if (command >= 0xE1 && command <= 0xE6) {
            sWords[0] = words[0];
            RunCommand();
        } else if (command >> 5 == 1 && (command & COMMAND_TEXTURE)) {
            sMode = PolygonMode(sMode, words);
        }
        i += CommandLength(command);
    }
}

static void DrawFineWords(void)
{
    if (sFineWordCount != 0 && sHasDrawer) {
        GpuSettings settings;

        Gpu_GetSettings(&settings);
        sDrawer->draw(sFineWords, sFineWordCount, &settings);
        FollowFineWords();
        sFineWordCount = 0;
    }
    if (sFineWordCount != 0) {
        sFineStart = GetSettings();
        Gpu_Run(DrawBand, FINE_BANDS);
        SetSettings(&sFineEnd);
        sFineWordCount = 0;
    }
}

static void KeepFineCommand(int length)
{
    if (sFineWordCount + length > FINE_WORDS_MAX) {
        Platform_Stop("The smooth picture has more commands than its memory can hold.");
    }
    memcpy(&sFineWords[sFineWordCount], sWords, (size_t)length * sizeof(sWords[0]));
    sFineWordCount += length;
}

void Gpu_Write(unsigned int word)
{
    if (sListener != NULL) {
        sListener(0, word);
    }
    if (sToVram.left > 0) {
        WriteTransfer(word);
        return;
    }
    sWords[sWordCount++] = word;
    if (sWordCount == CommandLength(sWords[0] >> 24)) {
        unsigned int command = sWords[0] >> 24;

        sWordCount = 0;
        if (!sIsFine) {
            RunCommand();
        } else if (command == 0x80 || command == 0xA0 || command == 0xC0) {
            /* A copy changes the VRAM, so the commands before it must be complete. They use sWords. */
            unsigned int words[COMMAND_MAX];

            memcpy(words, sWords, sizeof(words));
            DrawFineWords();
            memcpy(sWords, words, sizeof(words));
            /* The game ends each picture with copies of two pixels to their own place. They change nothing. */
            if (sHasDrawer && (command == 0x80 ? words[1] != words[2] || sMask != 0 : command == 0xA0)) {
                sDrawer->changeVram();
            }
            RunCommand();
        } else {
            KeepFineCommand(CommandLength(command));
        }
    }
}

/* End the command that waits, and the copy that is not complete. */
static void ClearCommand(void)
{
    sWordCount = 0;
    sToVram.left = 0;
    sFromVram.left = 0;
}

static void Reset(void)
{
    ClearCommand();
    sMode = 0;
    sTextureWindow = 0;
    sAreaStart = 0;
    sAreaEnd = 0;
    sOffset = 0;
    sMask = 0;
    sDisplay = sDisplayAtReset;
}

/* Command 0x10: a query. The next read gives the answer. The other numbers of a
   query leave the last answer. */
static void Query(unsigned int number)
{
    switch (number & 7) {
    case 2: sAnswer = sTextureWindow; break;
    case 3: sAnswer = sAreaStart; break;
    case 4: sAnswer = sAreaEnd; break;
    case 5: sAnswer = sOffset; break;
    default: break;
    }
}

void Gpu_Control(unsigned int word)
{
    if (sListener != NULL) {
        sListener(1, word);
    }
    switch (word >> 24) {
    case 0x00: Reset(); break;
    case 0x01: ClearCommand(); break;
    case 0x02: break; /* clear the interrupt of the GPU: no command raises it */
    case 0x03: sDisplay.on = !(word & 1); break;
    case 0x04: break; /* the direction of the DMA: the model has no DMA */
    case 0x05:
        sDisplay.x = (int)(word & 0x3FF);
        sDisplay.y = (int)(word >> 10 & 0x1FF);
        break;
    case 0x06:
        sDisplay.left = (int)(word & 0xFFF);
        sDisplay.right = (int)(word >> 12 & 0xFFF);
        break;
    case 0x07:
        sDisplay.top = (int)(word & 0x3FF);
        sDisplay.bottom = (int)(word >> 10 & 0x3FF);
        break;
    case 0x08: sDisplay.mode = word & 0xFF; break;
    case 0x10: Query(word); break;
    default:
        Platform_Stop("The game sent the command 0x%02X to the control port of the GPU. "
                      "The native build does not have this command.", word >> 24);
    }
}

unsigned int Gpu_Read(void)
{
    unsigned int word = 0;
    int half;

    if (sFromVram.left == 0) {
        return sAnswer;
    }
    for (half = 0; half < 2 && sFromVram.left > 0; half++) {
        word |= GetPixel(sFromVram.x + sFromVram.column, sFromVram.y + sFromVram.row) << half * 16;
        NextPixel(&sFromVram);
    }
    return word;
}

unsigned int Gpu_DrawMode(void)
{
    return sMode & 0x7FF;
}

const GpuDisplay *Gpu_GetDisplay(void)
{
    return &sDisplay;
}

void Gpu_SetSides(int columns)
{
    int row;

    if (columns < 0 || columns > GPU_SIDE_MAX) {
        Platform_Stop("The picture cannot have %d more columns at each side. The most is %d.", columns, GPU_SIDE_MAX);
    }
    for (row = 0; row < GPU_VRAM_HEIGHT; row++) {
        unsigned short *line = gGpuSides[row];

        if (columns != 0 && columns < sSides) {
            memmove(line, line + sSides - columns, 2 * (size_t)columns * sizeof(*line));
        } else {
            memset(line, 0, sizeof(gGpuSides[row]));
        }
    }
    sSides = columns;
}

void Gpu_KeepSides(int line)
{
    int row;

    sKeptSides = sSides;
    for (row = 0; row < GPU_KEPT_LINES; row++) {
        memcpy(sKept[row], gGpuSides[(line + row) & (GPU_VRAM_HEIGHT - 1)], sizeof(sKept[row]));
    }
}

void Gpu_SetKeptSides(unsigned short pixels[GPU_KEPT_LINES][2 * GPU_SIDE_MAX], int columns)
{
    sKeptSides = columns;
    memcpy(sKept, pixels, sizeof(sKept));
}

void Gpu_ShowKeptSides(int isOn)
{
    sShowsKept = isOn;
}

int Gpu_Sides(void)
{
    return sSides;
}

/* The words of a command that is not complete do not count: a list has only complete commands. */
void Gpu_GetSettings(GpuSettings *settings)
{
    if (sWordCount != 0 || sToVram.left != 0 || sFromVram.left != 0) {
        Platform_Stop("The program kept the GPU in the middle of a command.");
    }
    settings->mode = sMode;
    settings->textureWindow = sTextureWindow;
    settings->areaStart = sAreaStart;
    settings->areaEnd = sAreaEnd;
    settings->offset = sOffset;
    settings->mask = sMask;
    settings->display = sDisplay;
    settings->sides = sSides;
    settings->keptSides = sKeptSides;
    settings->showsKept = sShowsKept;
}

void Gpu_SetSettings(const GpuSettings *settings)
{
    sMode = settings->mode;
    sTextureWindow = settings->textureWindow;
    sAreaStart = settings->areaStart;
    sAreaEnd = settings->areaEnd;
    sOffset = settings->offset;
    sMask = settings->mask;
    sDisplay = settings->display;
    sSides = settings->sides;
    sKeptSides = settings->keptSides;
    sShowsKept = settings->showsKept;
}

void Gpu_GetKeptSides(unsigned short pixels[GPU_KEPT_LINES][2 * GPU_SIDE_MAX])
{
    memcpy(pixels, sKept, sizeof(sKept));
}

#ifdef GPU_HAS_FINE_PICTURE
static size_t FineBytes(int lines)
{
    return (size_t)(lines * sScale) * (size_t)(GPU_FINE_COLUMNS * sScale) * sizeof(*sFine[0]);
}

void Gpu_SetFineScale(int scale)
{
    int i, x;

    if (scale < 1 || scale > GPU_SCALE_MAX) {
        Platform_Stop("The picture cannot have %d pixels for each pixel of the PS1. The most is %d.", scale, GPU_SCALE_MAX);
    }
    if (scale == sScale && (sFine[0] == NULL) == (Gpu_FineDrawer() != NULL)) {
        return;
    }
    sScale = scale;
    if (Gpu_FineDrawer() != NULL) {
        for (i = 0; i < GPU_FINE_BUFFERS; i++) {
            free(sFine[i]); /* the drawer has its own memory */
            sFine[i] = NULL;
        }
        return;
    }
    for (i = 0; i < GPU_FINE_BUFFERS; i++) {
        free(sFine[i]);
        sFine[i] = calloc(1, FineBytes(GPU_PICTURE_HEIGHT));
        if (sFine[i] == NULL) {
            Platform_Stop("There is not sufficient memory for a picture of %d times the size.", scale);
        }
    }
    for (i = 0; i < 4; i++) {
        for (x = 0; x < FINE_COLUMNS_MAX + 4 * GPU_SCALE_MAX; x++) {
            sDitherRows[i][x] = kDither[i][x / scale & 3];
        }
    }
}

static int sStartsFrom;
static FineTexture *sFineTexture; /* of the drawer, from the last Gpu_EndFine */

static void StartBand(int band)
{
    int x, y;

    SetBand(band);
    if (sStartsFrom == GPU_FINE_BLACK) {
        memset(FinePlace(-GPU_SIDE_MAX * sScale, sBandTop * sScale), 0, FineBytes(sBandEnd - sBandTop));
        return;
    }
    if (sStartsFrom != GPU_FINE_VRAM) {
        memcpy(FinePlace(-GPU_SIDE_MAX * sScale, sBandTop * sScale),
               &sFine[sStartsFrom][FineBytes(sBandTop - sFineLine) / sizeof(*sFine[0])], FineBytes(sBandEnd - sBandTop));
        return;
    }
    for (y = sBandTop; y < sBandEnd; y++) {
        for (x = -GPU_SIDE_MAX; x < GPU_PICTURE_WIDTH + GPU_SIDE_MAX; x++) {
            const unsigned short *side = gGpuSides[y & (GPU_VRAM_HEIGHT - 1)];

            if (x >= 0 && x < GPU_PICTURE_WIDTH) {
                FillFine(x, y, *VramPlace(x, y));
            } else if (x < -sSides || x >= GPU_PICTURE_WIDTH + sSides) {
                FillFine(x, y, 0);
            } else {
                FillFine(x, y, side[x < 0 ? x + sSides : x - GPU_PICTURE_WIDTH + sSides]);
            }
        }
    }
}

void Gpu_SetFineDrawer(const GpuFineDrawer *drawer)
{
    sDrawer = drawer;
}

const GpuFineDrawer *Gpu_FineDrawer(void)
{
    return sDrawer != NULL && sDrawer->isReady() ? sDrawer : NULL;
}

FineTexture *Gpu_TakeFineTexture(FineTexture *old)
{
    FineTexture *texture = sFineTexture;

    if (old != NULL) {
        sDrawer->release(old);
    }
    sFineTexture = NULL;
    return texture;
}

/* Gpu_SetFineScale must come before it, because the drawer can stop between two pictures. */
void Gpu_StartFine(int line, int buffer, int from, int columns)
{
    sIsFine = 1;
    sFineLine = line;
    sFineBuffer = buffer;
    sStartsFrom = from;
    sHasDrawer = sFine[buffer] == NULL;
    if (sHasDrawer) {
        GpuFineStart start = { line, buffer, from, sScale, columns, gGpuVram[0], gGpuSides[0], sKept[0] };

        sDrawer->start(&start);
        return;
    }
    if (from != buffer) {
        Gpu_Run(StartBand, FINE_BANDS);
    }
}

void Gpu_EndFine(void)
{
    DrawFineWords();
    sIsFine = 0;
    if (sHasDrawer) {
        sFineTexture = sDrawer->end();
        sHasDrawer = 0;
    }
}

const unsigned short *Gpu_FineRow(int row)
{
    return &sFine[sFineBuffer][(size_t)row * (size_t)(GPU_FINE_COLUMNS * sScale)];
}

int Gpu_FineScale(void)
{
    return sScale;
}
#endif

static void MixPixel(unsigned short *place, unsigned int other, double part)
{
    unsigned int old = *place, pixel = old & 0x8000;
    int shift;

    for (shift = 0; shift < 15; shift += 5) {
        double a = old >> shift & 0x1F, b = other >> shift & 0x1F;

        pixel |= (unsigned int)(a + (b - a) * part + 0.5) << shift;
    }
    *place = (unsigned short)pixel;
}

void Gpu_MixColumn(int x, int y, int height, int from, double part)
{
    int move, line, i;

    if (sIsFine) {
        DrawFineWords(); /* the column mixes with the pixels that the commands draw, and they can set the offset */
    }
    move = Signed11(sOffset);
    y += Signed11(sOffset >> 11);
    if (sIsFine && sHasDrawer) {
        sDrawer->mixColumn(x + move, y, height, from + move, part);
        return;
    }
    if (sIsFine) {
        for (line = y * sScale; line < (y + height) * sScale; line++) {
            for (i = 0; i < sScale && line >= sFineLine * sScale && line < (sFineLine + GPU_PICTURE_HEIGHT) * sScale; i++) {
                MixPixel(FinePlace((x + move) * sScale + i, line), *FinePlace((from + move) * sScale + i, line), part);
            }
        }
        return;
    }
    for (line = y; line < y + height; line++) {
        MixPixel(DrawPlace(x + move, line), *DrawPlace(from + move, line), part);
    }
}

void Gpu_SetListener(GpuListener listener)
{
    sListener = listener;
}

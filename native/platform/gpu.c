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

/* The command that waits for more words. */
static unsigned int sWords[COMMAND_MAX];
static int sWordCount;
static Transfer sToVram;
static Transfer sFromVram;
static unsigned int sAnswer;

/* The settings of the commands 0xE1 to 0xE6, with no command number. */
static unsigned int sMode;
static unsigned int sTextureWindow;
static unsigned int sAreaStart;
static unsigned int sAreaEnd;
static unsigned int sOffset;
static unsigned int sMask;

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

/* Draw one pixel. The color has 8 bits, and the last step drops 3 of them. The
   pattern of the dither makes that loss less visible. */
static void DrawPixel(int x, int y, const int color[3], int u, int v, const Paint *paint)
{
    static const signed char dither[4][4] = { { -4, 0, -3, 1 }, { 2, -2, 3, -1 }, { -3, 1, -4, 0 }, { 3, -1, 2, -2 } };
    unsigned short *place = DrawPlace(x, y);
    unsigned int texel = 0, back = *place, pixel = 0;
    int i;

    if (paint->textured) {
        texel = ReadTexture(u, v, paint->clut);
        if (texel == 0) {
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        int part = color[i];

        if (paint->textured) {
            int own = (int)(texel >> i * 5 & 0x1F);

            part = paint->raw ? own << 3 : own * color[i] >> 4;
        }
        if (paint->dither) {
            part += dither[y & 3][x & 3];
        }
        part = (part < 0 ? 0 : part > 0xFF ? 0xFF : part) >> 3;
        if (paint->transparent && (!paint->textured || (texel & 0x8000))) {
            part = Mix((int)(back >> i * 5 & 0x1F), part);
        }
        pixel |= (unsigned int)part << i * 5;
    }
    PutPixel(place, pixel | (texel & 0x8000));
}

/* ---- The rectangles: 0x60 to 0x7F ---- */

static void Rectangle(void)
{
    static const int sizes[] = { 0, 1, 8, 16 }; /* 0: the command has a size */
    unsigned int command = sWords[0] >> 24;
    int size = sizes[command >> 3 & 3];
    unsigned int texture = sWords[2];
    Paint paint = { 0 };
    Area area = DrawingArea();
    int color[3];
    int left, top, width, height, x, y;

    paint.textured = (command & COMMAND_TEXTURE) != 0;
    paint.raw = (command & COMMAND_RAW) != 0;
    paint.transparent = (command & COMMAND_TRANSPARENT) != 0;
    paint.clut = texture >> 16;
    if (paint.textured && (sMode & MODE_FLIP) != 0) {
        Platform_Stop("The game drew a sprite that is reversed by the GPU. The native build does not have this.");
    }
    ReadColor(sWords[0], color);
    ReadPlace(sWords[1], &left, &top);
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
        ReadPlace(*word++, &corner[i].x, &corner[i].y);
        texture = paint.textured ? *word++ : 0;
        corner[i].value[VALUE_U] = (int)(texture & 0xFF);
        corner[i].value[VALUE_V] = (int)(texture >> 8 & 0xFF);
        if (i == 0) {
            paint.clut = texture >> 16;
        } else if (i == 1 && paint.textured) {
            /* The texture page stays for the next sprites, also if the polygon is too large. */
            sMode = (sMode & ~0x9FFu) | (texture >> 16 & 0x9FF);
        }
    }
    paint.dither = (sMode & MODE_DITHER) != 0 && (paint.textured ? !paint.raw : (command & COMMAND_SHADED) != 0);
    if (count == 4) {
        Triangle(&corner[1], &corner[3], &corner[2], &paint);
    }
    Triangle(&corner[0], &corner[1], &corner[2], &paint);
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
        sWordCount = 0;
        RunCommand();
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
static struct {
    unsigned short vram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
    unsigned short sides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];
    unsigned int mode, textureWindow, areaStart, areaEnd, offset, mask, answer;
    GpuDisplay display;
    GpuListener listener;
} sSaved;

void Gpu_Save(void)
{
    if (sWordCount != 0 || sToVram.left != 0 || sFromVram.left != 0) {
        Platform_Stop("The program kept the GPU in the middle of a command.");
    }
    memcpy(sSaved.vram, gGpuVram, sizeof(sSaved.vram));
    memcpy(sSaved.sides, gGpuSides, sizeof(sSaved.sides));
    sSaved.mode = sMode;
    sSaved.textureWindow = sTextureWindow;
    sSaved.areaStart = sAreaStart;
    sSaved.areaEnd = sAreaEnd;
    sSaved.offset = sOffset;
    sSaved.mask = sMask;
    sSaved.answer = sAnswer;
    sSaved.display = sDisplay;
    sSaved.listener = sListener;
    sListener = NULL;
}

void Gpu_PutBack(void)
{
    memcpy(gGpuVram, sSaved.vram, sizeof(sSaved.vram));
    memcpy(gGpuSides, sSaved.sides, sizeof(sSaved.sides));
    sMode = sSaved.mode;
    sTextureWindow = sSaved.textureWindow;
    sAreaStart = sSaved.areaStart;
    sAreaEnd = sSaved.areaEnd;
    sOffset = sSaved.offset;
    sMask = sSaved.mask;
    sAnswer = sSaved.answer;
    sDisplay = sSaved.display;
    sListener = sSaved.listener;
}

void Gpu_MixColumn(int x, int y, int height, int from, double part)
{
    int move = Signed11(sOffset), line, shift;

    y += Signed11(sOffset >> 11);
    for (line = y; line < y + height; line++) {
        unsigned short *place = DrawPlace(x + move, line);
        unsigned int old = *place, other = *DrawPlace(from + move, line), pixel = old & 0x8000;

        for (shift = 0; shift < 15; shift += 5) {
            double a = old >> shift & 0x1F, b = other >> shift & 0x1F;

            pixel |= (unsigned int)(a + (b - a) * part + 0.5) << shift;
        }
        *place = (unsigned short)pixel;
    }
}

void Gpu_SetListener(GpuListener listener)
{
    sListener = listener;
}

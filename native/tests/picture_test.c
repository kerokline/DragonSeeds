/*
 * The test of the picture part of the platform layer: the model of the GPU, LIBGPU,
 * and the parts of LIBGS and LIBGTE that the start of the game uses.
 *
 *   picture-test state        Check the VRAM, the display and the ordering tables
 *                             with invented values. It uses no game data.
 *   picture-test stop CASE    Do something that must stop the program.
 *   picture-test record FILE  Do the start of the game again with a record from the
 *                             emulator (tools/native/picture_record.lua). Compare
 *                             the words to the GPU, the state and the VRAM.
 *   picture-test draw FILE    Draw the invented commands of a record
 *                             (tools/native/gpu_record.lua), and compare the VRAM.
 *   picture-test replay FILE  Draw all words of a run of the game again (a record of
 *                             picture_record.lua with DS_END), and compare the VRAM.
 *   picture-test sort FILE    Make the packets of a record of tools/native/sort_record.lua.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "display.h"
#include "gpu.h"
#include "gs_state.h"
#include "libgpu.h"
#include "libgte.h"
#include "platform.h"
#include "ps1_addr.h"
#include "test_disc.h"
#include "wide_select.h"

void Psx_GsInitGraph(int width, int height, int flags, int dither, int rgb24);
void Psx_GsInit3D(void);
void Psx_GsDefDispBuff(int x0, int y0, int x1, int y1);
void Psx_GsSetOrign(int x, int y);
int Psx_GsGetActiveBuff(void);
void Psx_GsSwapDispBuff(void);
void Psx_GsClearOt(int offset, int point, GsOT *table);
void Psx_GsDrawOt(GsOT *table);
GsOT *Psx_GsSortOt(GsOT *from, GsOT *to);
void Psx_GsSortClear(int r, int g, int b, GsOT *table);
void Psx_GsSetProjection(int distance);
void Psx_GsSetLightMode(int mode);
void Psx_GsSetFogParam(GsFOGPARAM *fog);
void Psx_GsSetAmbient(int r, int g, int b);
int Psx_GsSetFlatLight(int id, GsF_LIGHT *light);
int Psx_GsSetRefView2(GsRVIEW2 *view);
void Psx_GsGetTimInfo(u32 *tim, GsIMAGE *image);
void Psx_GsSetWorkBase(u8 *base);
void Psx_GsSortLine(void *line, GsOT *table, int priority);
void Psx_GsSortBoxFill(GsBOXF *box, GsOT *table, int priority);
void Psx_GsSortPoly(void *polygon, GsOT *table, int priority);
void Psx_GsSortSprite(GsSPRITE *sprite, GsOT *table, int priority);
void Psx_GsSortFastSprite(GsSPRITE *sprite, GsOT *table, int priority);

static int sErrors;

/* Print the first errors only: one wrong line can give a thousand of them. */
static void Error(const char *name, unsigned int is, unsigned int expected)
{
    if (sErrors < 20) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, is, expected);
    }
    sErrors++;
}

static void Expect(const char *name, unsigned int is, unsigned int expected)
{
    if (is != expected) {
        Error(name, is, expected);
    }
}

/* ---- The words that go to the GPU ---- */

#define WORD_MAX 4096

typedef struct {
    unsigned int words[WORD_MAX];
    int count;
} WordList;

static WordList sSent[2]; /* GP0 and GP1 */

static void Record(int port, unsigned int word)
{
    WordList *list = &sSent[port];

    if (list->count == WORD_MAX) {
        Platform_Stop("The test sent more than %d words to the GPU.", WORD_MAX);
    }
    list->words[list->count++] = word;
}

/* ---- The check with invented values ---- */

static void CheckImages(void)
{
    static unsigned int image[6], back[6];
    RECT rect = { 100, 50, 3, 3 };
    RECT wide = { 1022, 511, 4, 2 };
    RECT empty = { 0, 0, 0, 4 };
    int i;

    for (i = 0; i < 6; i++) {
        image[i] = 0x10001u * (unsigned int)(i + 1) + 0x01000000u;
    }
    Expect("the result of LoadImage", (unsigned int)Psx_LoadImage(&rect, image), 0);
    Expect("the pixel (100, 50)", gGpuVram[50][100], 0x0001);
    Expect("the pixel (101, 50)", gGpuVram[50][101], 0x0101);
    Expect("the pixel (100, 51)", gGpuVram[51][100], 0x0102);
    Expect("the pixel (102, 52)", gGpuVram[52][102], 0x0005);
    Expect("the pixel (103, 50)", gGpuVram[50][103], 0);
    Psx_StoreImage(&rect, back);
    for (i = 0; i < 4; i++) {
        Expect("a word of StoreImage", back[i], image[i]);
    }
    /* The count of the pixels is odd, so half of the last word is not used. */
    Expect("the last word of StoreImage", back[4], image[4] & 0xFFFF);
    Expect("the word after the image", back[5], 0);

    Psx_MoveImage(&rect, 200, 60);
    Expect("the pixel (202, 62)", gGpuVram[62][202], 0x0005);
    Expect("the result of LoadImage with no pixel", (unsigned int)Psx_LoadImage(&empty, image), 0xFFFFFFFF);
    Expect("the result of MoveImage with no pixel", (unsigned int)Psx_MoveImage(&empty, 0, 0), 0xFFFFFFFF);

    /* A copy goes on at the other side of the VRAM. */
    Psx_LoadImage(&wide, image);
    Expect("the pixel (1023, 511)", gGpuVram[511][1023], 0x0101);
    Expect("the pixel (0, 511)", gGpuVram[511][0], 0x0002);
    Expect("the pixel (1, 0)", gGpuVram[0][1], 0x0104);
}

static void CheckClear(void)
{
    RECT even = { 64, 100, 64, 2 };
    RECT odd = { 5, 200, 7, 1 };

    /* 0x60 needs the area. ClearImage keeps the settings of the game. */
    Gpu_Write(0xE3000000 | 20 << 10 | 10);
    Gpu_Write(0xE4000000 | 30 << 10 | 12);
    Gpu_Write(0xE5000000 | 2 << 11 | 3);
    Psx_ClearImage(&even, 0xFF, 0, 8);
    Expect("the pixel (64, 100)", gGpuVram[100][64], 0x041F);
    Expect("the pixel (127, 101)", gGpuVram[101][127], 0x041F);
    Expect("the pixel (128, 100)", gGpuVram[100][128], 0);
    Psx_ClearImage(&odd, 0, 0xF8, 0);
    Expect("the pixel (4, 200)", gGpuVram[200][4], 0);
    Expect("the pixel (5, 200)", gGpuVram[200][5], 0x03E0);
    Expect("the pixel (11, 200)", gGpuVram[200][11], 0x03E0);
    Expect("the pixel (12, 200)", gGpuVram[200][12], 0);

    /* The rectangle has the size 5 x 5 at (8, 18), and the area cuts it. */
    Gpu_Write(0x600000F8);
    Gpu_Write(16 << 16 | 5);
    Gpu_Write(5 << 16 | 5);
    Expect("the pixel (9, 20)", gGpuVram[20][9], 0);
    Expect("the pixel (10, 19)", gGpuVram[19][10], 0);
    Expect("the pixel (10, 20)", gGpuVram[20][10], 0x001F);
    Expect("the pixel (12, 22)", gGpuVram[22][12], 0x001F);
    Expect("the pixel (13, 22)", gGpuVram[22][13], 0);

    /* The mask bit: set it, and then keep the pixels that have it. */
    Gpu_Write(0xE6000001);
    Gpu_Write(0x600000F8);
    Gpu_Write(16 << 16 | 7);
    Gpu_Write(5 << 16 | 1);
    Expect("the pixel (10, 21) with the mask", gGpuVram[21][10], 0x801F);
    Gpu_Write(0xE6000002);
    Gpu_Write(0x6000F800);
    Gpu_Write(16 << 16 | 5);
    Gpu_Write(5 << 16 | 5);
    Expect("the pixel (10, 21) after the mask", gGpuVram[21][10], 0x801F);
    Expect("the pixel (11, 21) after the mask", gGpuVram[21][11], 0x03E0);
    Gpu_Write(0xE6000000);
}

/* A box of one color. */
static void Box(unsigned int color, int x, int y, int w, int h)
{
    Gpu_Write(0x60000000 | color);
    Gpu_Write((unsigned int)y << 16 | ((unsigned int)x & 0xFFFF));
    Gpu_Write((unsigned int)h << 16 | (unsigned int)w);
}

/* The sides of the wide picture, with COLUMNS at each side. The VRAM must be the same with the sides
   and without them. */
static void CheckSides(int columns)
{
    static unsigned short retail[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
    static DisplayPicture picture;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        Gpu_Control(0);
        Gpu_SetSides(pass * columns);
        memset(gGpuVram, 0, sizeof(gGpuVram));
        gGpuVram[250][320] = 0x7C00; /* a texture next to the picture */
        Gpu_Write(0xE3000000 | 240 << 10);
        Gpu_Write(0xE4000000 | 479 << 10 | 319);
        /* The fill clears the picture. The box covers all of it. */
        Gpu_Write(0x020000F8);
        Gpu_Write(240 << 16);
        Gpu_Write(240 << 16 | 320);
        Expect("the left side after a fill", gGpuSides[479][0], pass * 0x001F);
        Box(0x00F800, 0, 240, 320, 240);
        Expect("the left side after a full box", gGpuSides[240][0], pass * 0x03E0);
        Expect("the right side after a full box", gGpuSides[479][2 * columns - 1], pass * 0x03E0);
        /* A box that is not full height goes to its own columns only. */
        Box(0x0000F8, 0, 250, 320, 4);
        Expect("the side next to a flat box", gGpuSides[250][columns - 1], pass * 0x03E0);
        Box(0x0000F8, -10, 260, 340, 4);
        Expect("the column -10", gGpuSides[260][columns - 10], pass * 0x001F);
        Expect("the column -11", gGpuSides[260][columns - 11], pass * 0x03E0);
        Expect("the column 329", gGpuSides[260][columns + 9], pass * 0x001F);
        Expect("the column 330", gGpuSides[260][columns + 10], pass * 0x03E0);
        /* A triangle from the first column to the column after the last one. */
        Gpu_Write(0x20F80000);
        Gpu_Write(300 << 16 | ((unsigned int)-columns & 0xFFFF));
        Gpu_Write(300 << 16 | (unsigned int)(320 + columns));
        Gpu_Write(340 << 16 | ((unsigned int)-columns & 0xFFFF));
        Expect("the first column of a triangle", gGpuSides[300][0], pass * 0x7C00);
        Expect("the last column of a triangle", gGpuSides[300][2 * columns - 1], pass * 0x7C00);
        /* An area that starts in the left side has only its own columns. */
        if (pass != 0) {
            Gpu_Write(0xE3000000 | GPU_AREA_LEFT | 240 << 10 | (unsigned int)(1024 - 20));
            Gpu_Write(0xE4000000 | 479 << 10 | 9);
            Box(0x0000F8, -30, 280, 60, 4);
            Expect("the column -20 of a left area", gGpuSides[280][columns - 20], 0x001F);
            Expect("the column -21 of a left area", gGpuSides[280][columns - 21], 0x03E0);
            Expect("the column 9 of a left area", gGpuVram[280][9], 0x001F);
            Expect("the column 10 of a left area", gGpuVram[280][10], 0x03E0);
            /* The VRAM after the two passes must be the same. */
            Gpu_Write(0xE3000000 | 240 << 10);
            Gpu_Write(0xE4000000 | 479 << 10 | 319);
            Box(0x00F800, 0, 280, 320, 4);
        }
        /* An area that is not as wide as the picture has no sides. */
        Gpu_Write(0xE4000000 | 479 << 10 | 318);
        Box(0x0000F8, -10, 270, 340, 4);
        Expect("the side with a small area", gGpuSides[270][columns - 1], pass * 0x03E0);
        Expect("the texture next to the picture", gGpuVram[250][320], 0x7C00);

        Gpu_Control(0x03000000);
        Gpu_Control(0x05000000 | 240 << 10);
        Gpu_Control(0x06000000 | 0xC60260);
        Gpu_Control(0x07000000 | 256 << 10 | 16);
        Gpu_Control(0x08000001);
        Display_ReadWide(&picture, columns);
        Expect("the width of the wide picture", (unsigned int)picture.width, 320 + 2 * (unsigned int)columns);
        Expect("the height of the wide picture", (unsigned int)picture.height, 240);
        /* A scene with fewer sides than the picture is in the center. */
        Display_ReadWide(&picture, columns + 8);
        Expect("the width of a picture with more sides", (unsigned int)picture.width, 336 + 2 * (unsigned int)columns);
        Expect("the column before the scene", picture.pixels[20][columns - 3][0], 0);
        Expect("the first red column of the scene", picture.pixels[20][columns - 2][0], pass * 0xFF);
        Expect("the first red column of the retail picture", picture.pixels[20][columns + 8][0], 0xFF);
        Expect("the last red column of the scene", picture.pixels[20][columns + 337][0], pass * 0xFF);
        Expect("the column after the scene", picture.pixels[20][columns + 338][0], 0);
        Display_ReadWide(&picture, columns);
        Expect("the red of the column -10", picture.pixels[20][columns - 10][0], pass * 0xFF);
        Expect("the red of the column 0", picture.pixels[20][columns][0], 0xFF);
        Expect("the red of the column 319", picture.pixels[20][columns + 319][0], 0xFF);
        Expect("the red of the column 329", picture.pixels[20][columns + 329][0], pass * 0xFF);
        Expect("the red of the column 330", picture.pixels[20][columns + 330][0], 0);
        if (pass == 0) {
            memcpy(retail, gGpuVram, sizeof(retail));
        }
    }
    /* The kept sides show after a clear, also with fewer columns. */
    Gpu_SetSides(columns);
    gGpuSides[241][0] = 0x1111;
    gGpuSides[241][1] = 0x2222;
    gGpuSides[241][2 * columns - 2] = 0x3333;
    Gpu_KeepSides(240);
    Gpu_SetSides(columns - 1);
    for (pass = 0; pass < 2; pass++) {
        Gpu_ShowKeptSides(pass);
        Gpu_Write(0x020000F8);
        Gpu_Write(0);
        Gpu_Write(240 << 16 | 320);
        Expect("the first kept column", gGpuSides[1][0], pass ? 0x2222 : 0x001F);
        Expect("the last kept column", gGpuSides[1][2 * columns - 3], pass ? 0x3333 : 0x001F);
        Expect("a kept line does not go to the next line", gGpuSides[2][0], pass ? 0 : 0x001F);
        Expect("a clear with the kept sides", gGpuVram[1][0], 0x001F);
    }
    Gpu_ShowKeptSides(0);
    Gpu_Write(0x02000000);
    Gpu_Write(0);
    Gpu_Write(240 << 16 | 320);
    Expect("the VRAM is the same with the sides", memcmp(retail, gGpuVram, sizeof(retail)) == 0, 1);
    Gpu_SetSides(0);
    Gpu_Control(0);
    memset(gGpuVram, 0, sizeof(gGpuVram));
}

/* Draw TABLE, and compare the first word of each packet that is not of the library. */
static void ExpectPackets(const char *name, GsOT *table, const char *expected)
{
    char found[32];
    int count = 0;
    int i;

    sSent[0].count = 0;
    Gpu_SetListener(Record);
    Psx_GsDrawOt(table);
    Gpu_SetListener(NULL);
    for (i = 0; i < sSent[0].count && count < 31; i++) {
        if (sSent[0].words[i] >> 8 == 0xE20000) {
            found[count++] = (char)(sSent[0].words[i] & 0xFF);
        }
    }
    found[count] = '\0';
    if (strcmp(found, expected) != 0) {
        printf("ERROR: the packets of %s are \"%s\". They must be \"%s\".\n", name, found, expected);
        sErrors++;
    }
}

static void CheckTables(void)
{
    static GsOT_TAG tags[3][4];
    static unsigned int packets[5][2];
    GsOT first = { 2, tags[0], 0, 0, NULL };
    GsOT second = { 2, tags[1], 0, 0, NULL };
    GsOT empty = { 2, tags[2], 0, 0, NULL };
    int i;

    for (i = 0; i < 5; i++) {
        packets[i][0] = 1u << 24;
        packets[i][1] = 0xE2000000u | (unsigned int)('a' + i);
    }
    Psx_GsClearOt(0, 0, &first);
    Psx_GsClearOt(4, 6, &second);
    ExpectPackets("an empty table", &first, "");
    Psx_AddPrim(&tags[0][0], packets[0]);
    Psx_AddPrim(&tags[0][3], packets[1]);
    Psx_AddPrim(&tags[0][3], packets[2]);
    ExpectPackets("the first table", &first, "cba");
    Psx_AddPrim(&tags[1][1], packets[3]);
    Psx_AddPrim(&tags[1][2], packets[4]);
    ExpectPackets("the second table", &second, "ed");

    /* The point 6 of the second table goes to the entry 2 of the first one. */
    first.offset = 4;
    Psx_GsSortOt(&second, &first);
    ExpectPackets("the two tables", &first, "cbeda");
    /* An empty table adds nothing. */
    Psx_GsClearOt(0, 5, &empty);
    Psx_GsSortOt(&empty, &first);
    ExpectPackets("the table after an empty one", &first, "cbeda");
}

static void CheckFrames(void)
{
    static GsOT_TAG tags[4];
    GsOT table = { 2, tags, 0, 0, NULL };
    const GpuDisplay *display = Gpu_GetDisplay();

    Psx_GsInitGraph(320, 240, 4, 0, 0);
    Psx_GsDefDispBuff(0, 0, 320, 240);
    Psx_GsSetOrign(160, 120);
    Psx_SetDispMask(0);
    Expect("the display after SetDispMask(0)", (unsigned int)display->on, 0);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSortClear(0, 0, 0xFF, &table);
    Psx_GsDrawOt(&table);
    Expect("the pixel (319, 239) after GsSortClear", gGpuVram[239][319], 0x7C00);
    Expect("the pixel (320, 240) after GsSortClear", gGpuVram[240][320], 0);

    Psx_GsSwapDispBuff();
    Expect("the active buffer", (unsigned int)Psx_GsGetActiveBuff(), 1);
    Expect("the display after GsSwapDispBuff", (unsigned int)display->on, 1);
    Expect("the x of the display", (unsigned int)display->x, 0);
    Expect("the x of the drawing offset", (unsigned int)GsDRAWENV.ofs[0], 480);
    Expect("the y of the clip area", (unsigned int)GsDRAWENV.clip.y, 240);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSortClear(0xFF, 0, 0, &table);
    Psx_GsDrawOt(&table);
    Expect("the pixel (320, 240) of the second buffer", gGpuVram[240][320], 0x001F);
    Psx_GsSwapDispBuff();
    Expect("the active buffer after two changes", (unsigned int)Psx_GsGetActiveBuff(), 0);
    Expect("the x of the second display", (unsigned int)display->x, 320);
    Expect("the y of the second display", (unsigned int)display->y, 240);
}

/* A TIM with a CLUT, and one with no CLUT. The numbers of a place can be negative. */
static void CheckTims(void)
{
    static u32 with[] = { 9, 20, 2 << 16 | 1, 1 << 16 | 4, 0, 0, 16, 0xFFFE0003, 6 << 16 | 5, 0 };
    static u32 without[] = { 2, 16, 8 << 16 | 7, 10 << 16 | 9, 0 };
    GsIMAGE image;

    memset(&image, 0, sizeof(image));
    Psx_GsGetTimInfo(with, &image);
    Expect("the mode of the TIM", image.pmode, 9);
    Expect("the x of the CLUT", (unsigned int)image.cx, 1);
    Expect("the y of the CLUT", (unsigned int)image.cy, 2);
    Expect("the width of the CLUT", image.cw, 4);
    Expect("the height of the CLUT", image.ch, 1);
    Expect("the place of the CLUT data", image.clut == &with[4], 1);
    Expect("the x of the picture", (unsigned int)image.px, 3);
    Expect("the y of the picture", (unsigned int)image.py, (unsigned int)-2);
    Expect("the width of the picture", image.pw, 5);
    Expect("the height of the picture", image.ph, 6);
    Expect("the place of the picture data", image.pixel == &with[9], 1);

    Psx_GsGetTimInfo(without, &image);
    Expect("the mode of the second TIM", image.pmode, 2);
    Expect("the x of the second picture", (unsigned int)image.px, 7);
    Expect("the y of the second picture", (unsigned int)image.py, 8);
    Expect("the width of the second picture", image.pw, 9);
    Expect("the height of the second picture", image.ph, 10);
    Expect("the place of the second picture data", image.pixel == &without[4], 1);
    Expect("the CLUT that does not change", image.clut == &with[4] && image.cw == 4, 1);
}

/* ---- The drawing commands, with invented values ---- */

static void Send(const unsigned int *words, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        Gpu_Write(words[i]);
    }
}
#define SEND(...) \
    do { \
        const unsigned int words[] = { __VA_ARGS__ }; \
        Send(words, (int)(sizeof(words) / sizeof(words[0]))); \
    } while (0)

#define AT(x, y) ((unsigned int)(y) << 16 | (unsigned int)(x))

/* The count of the pixels of COLOR in a part of the VRAM. */
static unsigned int CountPixels(int left, int top, int width, int height, unsigned int color)
{
    unsigned int count = 0;
    int x, y;

    for (y = top; y < top + height; y++) {
        for (x = left; x < left + width; x++) {
            count += gGpuVram[y][x] == color;
        }
    }
    return count;
}

static void CheckDrawing(void)
{
    static const unsigned short colors[4] = { 0, 0x001F, 0x83E0, 0x7C00 };
    int i;

    Psx_ResetGraph(0);
    memset(gGpuVram, 0, sizeof(gGpuVram));
    SEND(0xE3000000, 0xE407FFFF, 0xE5000000);

    /* Two triangles that share an edge draw each pixel one time. */
    SEND(0x2A080808, AT(10, 10), AT(20, 10), AT(10, 20), AT(20, 20));
    SEND(0xE1000020);
    SEND(0x2A080808, AT(30, 10), AT(37, 12), AT(31, 23), AT(39, 25));
    Expect("the pixels of the quad", CountPixels(0, 0, 60, 60, 0x0421) > 0, 1);
    Expect("the pixels that the quad draws two times", CountPixels(28, 0, 40, 60, 0x0842), 0);
    Expect("the pixel (10, 10) of the quad", gGpuVram[10][10] != 0x7FFF, 1);
    Expect("the pixel (20, 10) at the right edge", gGpuVram[10][20], 0);
    Expect("the pixel (10, 20) at the lower edge", gGpuVram[20][10], 0);

    /* Too large: 1024 columns. 1023 is correct. */
    SEND(0x20FFFFFF, AT(0, 100), AT(0x3FF, 100), AT(0xFFFF, 110));
    Expect("a triangle that is too large", CountPixels(0, 100, 1024, 10, 0x7FFF), 0);
    SEND(0x20FFFFFF, AT(0, 100), AT(0x3FF, 100), AT(0, 110));
    Expect("a large triangle", CountPixels(0, 100, 1024, 10, 0x7FFF) > 0, 1);

    /* The shades go from 0 to 0xFF, and the dither changes them only if it is on. */
    SEND(0xE1000000, 0x38000000, AT(0, 200), 0x000000FF, AT(256, 200), 0, AT(0, 204), 0x000000FF, AT(256, 204));
    Expect("the shade at 8", gGpuVram[200][8], 1);
    Expect("the shade at 255", gGpuVram[203][255], 31);
    Expect("the shade at 100", gGpuVram[201][100], gGpuVram[202][100]);

    /* The four ways to mix: the picture has 10, and the color has 20. */
    for (i = 0; i < 4; i++) {
        static const unsigned int mixed[4] = { 15, 30, 0, 15 };

        SEND(0xE1000000 | (unsigned int)i << 5, 0x68000050, AT(300 + i, 200), 0x6A0000A0, AT(300 + i, 200));
        Expect("a mixed pixel", gGpuVram[200][300 + i], mixed[i]);
    }

    /* A texture of 4 bits with the numbers 0, 1, 2, 3. The number 0 is transparent, and
       only the color 2 has the bit that lets it mix. */
    gGpuVram[0][640] = 0x3210;
    for (i = 0; i < 4; i++) {
        gGpuVram[300][640 + i] = colors[i];
    }
    SEND(0xE1000000 | 10, 0x65000000, AT(400, 200), 300 << 22 | 40 << 16, AT(4, 1));
    Expect("the pixel with the number 0", gGpuVram[200][400], 0);
    Expect("the pixel with the number 1", gGpuVram[200][401], 0x001F);
    Expect("the pixel with the number 2", gGpuVram[200][402], 0x83E0);
    SEND(0x64404040, AT(400, 201), 300 << 22 | 40 << 16, AT(4, 1));
    Expect("the pixel with half of the light", gGpuVram[201][403], 0x3C00);
    SEND(0x64FFFFFF, AT(400, 202), 300 << 22 | 40 << 16, AT(4, 1));
    Expect("the pixel with twice the light", gGpuVram[202][403], 0x7C00);
    SEND(0xE1000020 | 10, 0x68FFFFFF, AT(401, 203), 0x68FFFFFF, AT(402, 203));
    SEND(0x67000000, AT(400, 203), 300 << 22 | 40 << 16, AT(4, 1));
    Expect("the pixel that does not mix", gGpuVram[203][401], 0x001F);
    Expect("the pixel that mixes", gGpuVram[203][402], 0xFFFF);
    /* The window repeats the first 8 pixels: 8 is 0 again. */
    SEND(0xE200001F, 0x65000000, AT(410, 200), 300 << 22 | 40 << 16 | 9, AT(1, 1), 0xE2000000);
    Expect("the pixel in a texture window", gGpuVram[200][410], 0x001F);

    /* A line has both ends, in each direction. */
    SEND(0x400000F8, AT(500, 200), AT(509, 205));
    Expect("the pixels of a line", CountPixels(490, 190, 40, 40, 0x001F), 10);
    Expect("the end of the line", gGpuVram[205][509], 0x001F);
    SEND(0x4000F800, AT(500, 209), AT(500, 200));
    Expect("the pixels of a line that goes up", CountPixels(490, 190, 40, 40, 0x03E0), 10);
    SEND(0x40F80000, AT(520, 200), AT(520, 200));
    Expect("a line of one pixel", gGpuVram[200][520], 0x7C00);
}

/* ---- The sprites of LIBGS ---- */

static void ExpectWords(const char *name, GsOT *table, const unsigned int *expected, int count)
{
    int i;

    sSent[0].count = 0;
    Gpu_SetListener(Record);
    Psx_GsDrawOt(table);
    Gpu_SetListener(NULL);
    /* The list ends with the 8 words of the library. */
    Expect(name, (unsigned int)sSent[0].count, (unsigned int)count + 8);
    for (i = 0; i < count; i++) {
        Expect(name, sSent[0].words[i], expected[i]);
    }
}

static void CheckSprites(void)
{
    static GsOT_TAG tags[4];
    static u8 work[256] __attribute__((aligned(8)));
    static const unsigned int plain[] = { 0xE100032B, 0x66302010, AT(5, 10), 0x4B380605, AT(16, 8) };
    static const unsigned int reversed[] = { 0x2C302010, AT(7, 13), 0x4B380614, AT(23, 13), 0x000B0605,
                                             AT(7, 21), 0x00000D14, AT(23, 21), 0x00000D05 };
    static const unsigned int large[] = { 0x2C302010, AT(3, 7), 0x4B380605, AT(35, 7), 0x000B0614,
                                          AT(3, 15), 0x00000D05, AT(35, 15), 0x00000D14 };
    static const unsigned int box[] = { 0xE1000240, 0x62030201, AT(1, 0xFFFE), AT(3, 4) };
    static const unsigned int corners[] = { 0x28010203, AT(1, 2), AT(3, 4), AT(5, 6), AT(7, 8) };
    unsigned int polygon[] = { 5u << 24, 0x28010203, AT(1, 2), AT(3, 4), AT(5, 6), AT(7, 8) };
    GsBOXF filled = { 0x60000000, 1, -2, 3, 4, 1, 2, 3 };
    GsSPRITE sprite = { 0x52000000, 7, 13, 16, 8, 0x0B, 5, 6, 0x380, 0x12C,
                        0x10, 0x20, 0x30, 2, 3, 0x1000, 0x1000, 0 };
    GsOT table = { 2, tags, 0, 0, NULL };

    Psx_GsInitGraph(320, 240, 4, 0, 0);
    Psx_GsSetProjection(1000);
    Psx_GsSetWorkBase(work);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSortSprite(&sprite, &table, 1);
    ExpectWords("a sprite", &table, plain, 5);

    Psx_GsClearOt(0, 0, &table);
    sprite.attribute = 0x00800000;
    sprite.mx = sprite.my = 0;
    Psx_GsSortSprite(&sprite, &table, 1);
    ExpectWords("a reversed sprite", &table, reversed, 9);

    Psx_GsClearOt(0, 0, &table);
    sprite.attribute = 0;
    sprite.mx = 2;
    sprite.my = 6;
    sprite.scalex = 0x2000;
    Psx_GsSortSprite(&sprite, &table, 1);
    ExpectWords("a sprite with a scale", &table, large, 9);

    Psx_GsClearOt(0, 0, &table);
    sprite.attribute = 0x80000000;
    Psx_GsSortSprite(&sprite, &table, 1);
    Psx_GsSortFastSprite(&sprite, &table, 1);
    ExpectWords("a sprite that is hidden", &table, plain, 0);
    Psx_GsSortBoxFill(&filled, &table, 3);
    ExpectWords("a box", &table, box, 4);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSetWorkBase(work);
    Psx_GsSortPoly(polygon, &table, 0);
    ExpectWords("a polygon", &table, corners, 5);
}

static void CheckState(void)
{
    int i;

    Psx_ResetGraph(0);
    CheckImages();
    CheckClear();
    for (i = WIDE_16_10; i < WIDE_RATIOS; i++) {
        CheckSides(Wide_RatioColumns(i));
    }
    CheckTables();
    CheckFrames();
    CheckTims();
    CheckDrawing();
    CheckSprites();
}

/* ---- The cases that stop the program ---- */

static void Stop(const char *name)
{
    static unsigned int packet[2];

    Psx_ResetGraph(0);
    if (strcmp(name, "command") == 0) {
        Gpu_Write(0x48000000); /* a list of lines */
    } else if (strcmp(name, "link-0") == 0) {
        LibGpu_DrawOTag(packet);
    } else if (strcmp(name, "priority") == 0) {
        static GsOT_TAG tags[4];
        static u8 work[64] __attribute__((aligned(8)));
        GsOT table = { 2, tags, 0, 0, NULL };
        GsBOXF box = { 0, 0, 0, 1, 1, 0, 0, 0 };

        Psx_GsSetWorkBase(work);
        Psx_GsClearOt(0, 0, &table);
        Psx_GsSortBoxFill(&box, &table, 9);
    } else if (strcmp(name, "loop") == 0) {
        packet[0] = PS1_LINK(packet);
        LibGpu_DrawOTag(packet);
    } else {
        printf("ERROR: there is no case \"%s\".\n", name);
        exit(2);
    }
    printf("ERROR: the program did not stop.\n");
    exit(1);
}

/* ---- The compare with a record ---- */

static char *sText;

/* The lines of one name, in the order of the record. */
typedef struct {
    const char *name;
    const char *at;
    int count;
} Lines;

static void ReadRecord(const char *path)
{
    FILE *file = fopen(path, "rb");
    long size;

    if (file == NULL || fseek(file, 0, SEEK_END) != 0 || (size = ftell(file)) < 0) {
        printf("ERROR: the test cannot read %s.\n", path);
        exit(2);
    }
    rewind(file);
    sText = malloc((size_t)size + 1);
    if (sText == NULL || fread(sText, 1, (size_t)size, file) != (size_t)size) {
        printf("ERROR: the test cannot read %s.\n", path);
        exit(2);
    }
    sText[size] = '\0';
    fclose(file);
}

/* The text after the name in the next line of that name, or null. */
static const char *NextLine(Lines *lines)
{
    const char *at = lines->at == NULL ? sText : lines->at;
    size_t length = strlen(lines->name);

    while (*at != '\0') {
        const char *end = at + strcspn(at, "\n");
        const char *text = at;

        at = *end == '\0' ? end : end + 1;
        if (strncmp(text, lines->name, length) == 0 && text[length] == ' ') {
            lines->at = at;
            lines->count++;
            return text + length;
        }
    }
    lines->at = at;
    return NULL;
}

/* Read the next number of a line. The result is 0 at the end of the line. */
static int NextWord(const char **text, unsigned int *word)
{
    char *end;

    while (**text == ' ') {
        (*text)++;
    }
    if (**text == '\0' || **text == '\n' || **text == '\r') {
        return 0;
    }
    *word = (unsigned int)strtoul(*text, &end, 16);
    if (end == *text) {
        printf("ERROR: a line of the record has a wrong number.\n");
        exit(2);
    }
    *text = end;
    return 1;
}

static unsigned int NeedWord(const char **text)
{
    unsigned int word = 0;

    if (!NextWord(text, &word)) {
        printf("ERROR: a line of the record is not complete.\n");
        exit(2);
    }
    return word;
}

static int HexDigit(char c)
{
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

/* Compare the SIZE bytes of an object with the next bytes of a line. SKIP is the
   place of two bytes that have no meaning, or -1. */
static void CompareBytes(const char *name, const char **text, const void *object, int size, int skip)
{
    const unsigned char *bytes = object;
    int i;

    while (**text == ' ') {
        (*text)++;
    }
    for (i = 0; i < size; i++) {
        int high = HexDigit((*text)[0]);
        int low = high < 0 ? -1 : HexDigit((*text)[1]);

        if (low < 0) {
            printf("ERROR: the bytes of %s in the record are not complete.\n", name);
            exit(2);
        }
        *text += 2;
        if (skip >= 0 && (i == skip || i == skip + 1)) {
            continue;
        }
        if (bytes[i] != high * 16 + low) {
            char place[64];

            snprintf(place, sizeof(place), "the byte 0x%X of %s", (unsigned int)i, name);
            Error(place, bytes[i], (unsigned int)(high * 16 + low));
        }
    }
}

/* The two bytes after the nine numbers of a MATRIX have no meaning. */
#define MATRIX_GAP 0x12

static void DoViews(void)
{
    Lines lines = { "view", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        GsRVIEW2 view;

        view.vpx = (s32)NeedWord(&text);
        view.vpy = (s32)NeedWord(&text);
        view.vpz = (s32)NeedWord(&text);
        view.vrx = (s32)NeedWord(&text);
        view.vry = (s32)NeedWord(&text);
        view.vrz = (s32)NeedWord(&text);
        view.rz = (s32)NeedWord(&text);
        view.super = NULL;
        Expect("the result of GsSetRefView2", (unsigned int)Psx_GsSetRefView2(&view), NeedWord(&text));
        CompareBytes("the screen matrix", &text, &gGs.screen, 0x20, MATRIX_GAP);
        CompareBytes("the view matrix", &text, &gGs.view, 0x20, MATRIX_GAP);
    }
    printf("%d calls of GsSetRefView2\n", lines.count);
    Expect("no call of GsSetRefView2", lines.count == 0, 0);
}

static void DoLights(void)
{
    Lines lines = { "light", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        int id = (int)NeedWord(&text);
        GsF_LIGHT light;
        unsigned int color;

        light.vx = (s32)NeedWord(&text);
        light.vy = (s32)NeedWord(&text);
        light.vz = (s32)NeedWord(&text);
        color = NeedWord(&text);
        light.r = (u8)color;
        light.g = (u8)(color >> 8);
        light.b = (u8)(color >> 16);
        Expect("the result of GsSetFlatLight", (unsigned int)Psx_GsSetFlatLight(id, &light), NeedWord(&text));
        CompareBytes("the light direction", &text, &gGs.lightDirection, 0x20, MATRIX_GAP);
        CompareBytes("the light color", &text, &gGs.lightColor, 0x20, MATRIX_GAP);
    }
    printf("%d calls of GsSetFlatLight\n", lines.count);
    Expect("no call of GsSetFlatLight", lines.count == 0, 0);
}

static void CompareState(void)
{
    const struct {
        const char *name;
        const void *object;
        int size;
        int skip;
    } objects[] = {
        { "env", &GsDRAWENV, 0x5C, -1 },
        { "disp", &GsDISPENV, 0x14, -1 },
        { "bufferX", PSDBASEX, 4, -1 },
        { "bufferY", PSDBASEY, 4, -1 },
        { "packetX", gGs.packetX, 4, -1 },
        { "packetY", gGs.packetY, 4, -1 },
        { "origin", gGs.origin, 4, -1 },
        { "position", gGs.position, 4, -1 },
        { "clip", &gGs.clip, 8, -1 },
        { "count", &gGs.frameCount, 4, -1 },
        { "active", &gActiveBuffer, 2, -1 },
        { "gpuOffset", &gGs.offsetInGpu, 2, -1 },
        { "width", &gGs.width, 4, -1 },
        { "height", &gGs.height, 4, -1 },
        { "lightMode", &gGs.lightMode, 4, -1 },
        { "direction", &gGs.lightDirection, 0x20, MATRIX_GAP },
        { "color", &gGs.lightColor, 0x20, MATRIX_GAP },
        { "ls", &gGs.screen, 0x20, MATRIX_GAP },
        { "identity", &gGs.identity, 0x20, MATRIX_GAP },
        { "ws", &gGs.view, 0x20, MATRIX_GAP },
        { "aspect", &gGs.aspect, 0x20, MATRIX_GAP },
    };
    const int count = (int)(sizeof(objects) / sizeof(objects[0]));
    Lines states = { "state", NULL, 0 };
    Lines registers = { "gte", NULL, 0 };
    const char *text;
    int i;

    while ((text = NextLine(&states)) != NULL) {
        for (i = 0; i < count; i++) {
            size_t length = strlen(objects[i].name);

            if (strncmp(text + 1, objects[i].name, length) == 0 && text[1 + length] == ' ') {
                text += 1 + length;
                CompareBytes(objects[i].name, &text, objects[i].object, objects[i].size, objects[i].skip);
                break;
            }
        }
        Expect("a state line with a name that the test does not know", i == count, 0);
    }
    Expect("the count of the state lines", (unsigned int)states.count, (unsigned int)count);

    text = NextLine(&registers);
    if (text == NULL) {
        printf("ERROR: the record has no gte line.\n");
        exit(2);
    }
    for (i = 0; i < GTE_CONTROL_COUNT; i++) {
        char name[40];

        snprintf(name, sizeof(name), "the GTE control register %d", i);
        Expect(name, (unsigned int)gGteControl[i], NeedWord(&text));
    }
}

/* Compare the words that the test sent to one port, from FIRST. */
static void CompareSent(const char *name, int port, int first)
{
    Lines lines = { name, NULL, 0 };
    const char *text;
    int at = first;

    while ((text = NextLine(&lines)) != NULL) {
        unsigned int word;

        while (NextWord(&text, &word)) {
            Expect(name, at < sSent[port].count ? sSent[port].words[at] : 0xFFFFFFFF, word);
            at++;
        }
    }
    Expect("the count of the words to the GPU", (unsigned int)sSent[port].count, (unsigned int)at);
    printf("%d words of \"%s\" lines\n", at - first, name);
    Expect("no line in the record", lines.count == 0, 0);
}

static void DoLoad(const char *text)
{
    RECT rect;
    unsigned int *words;
    int count, i;

    rect.x = (s16)NeedWord(&text);
    rect.y = (s16)NeedWord(&text);
    rect.w = (s16)NeedWord(&text);
    rect.h = (s16)NeedWord(&text);
    count = (rect.w * rect.h + 1) / 2;
    words = malloc((size_t)count * sizeof(*words) + 1);
    if (words == NULL) {
        printf("ERROR: no memory for an image.\n");
        exit(2);
    }
    for (i = 0; i < count; i++) {
        words[i] = NeedWord(&text);
    }
    Psx_LoadImage(&rect, words);
    free(words);
}

static void DoLoads(void)
{
    Lines lines = { "load", NULL, 0 };
    const char *text;

    while ((text = NextLine(&lines)) != NULL) {
        DoLoad(text);
    }
    printf("%d images\n", lines.count);
}

/* Read the VRAM lines of one name. A line that is not in the record is all zero. */
static void ReadVram(const char *name, unsigned short vram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH])
{
    Lines lines = { name, NULL, 0 };
    const char *text;

    memset(vram, 0, sizeof(gGpuVram));
    while ((text = NextLine(&lines)) != NULL) {
        unsigned int y = NeedWord(&text);
        int x, digit;

        text++;
        for (x = 0; x < GPU_VRAM_WIDTH && y < GPU_VRAM_HEIGHT; x++) {
            for (digit = 0; digit < 4; digit++, text++) {
                if (HexDigit(*text) < 0) {
                    printf("ERROR: the line %u of the VRAM in the record is not complete.\n", y);
                    exit(2);
                }
                vram[y][x] = (unsigned short)(vram[y][x] << 4 | HexDigit(*text));
            }
        }
    }
    printf("%d lines of \"%s\"\n", lines.count, name);
}

static void CompareVram(void)
{
    static unsigned short expected[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];
    int x, y;

    ReadVram("end", expected);
    for (y = 0; y < GPU_VRAM_HEIGHT; y++) {
        for (x = 0; x < GPU_VRAM_WIDTH; x++) {
            if (gGpuVram[y][x] != expected[y][x]) {
                char name[40];

                snprintf(name, sizeof(name), "the pixel (%d, %d)", x, y);
                Error(name, gGpuVram[y][x], expected[y][x]);
            }
        }
    }
}

/* The calls of the game, from Game_Main to the first picture. */
static void CheckRecord(const char *path)
{
    static GsOT_TAG tags[16];
    GsOT table = { 4, tags, 0, 0, NULL };
    GsFOGPARAM fog = { -6400, 0x1400000, 0, 0, 0 };

    ReadRecord(path);
    ReadVram("start", gGpuVram);
    Gpu_SetListener(Record);
    Psx_GsInitGraph(320, 240, 4, 0, 0);
    Psx_GsDefDispBuff(0, 0, 0, 0);
    Psx_GsInit3D();
    Psx_GsSetOrign(160, 120);
    Psx_GsClearOt(0, 0, &table);
    Psx_GsSetProjection(1000);
    DoViews();
    DoLights();
    Psx_GsSetAmbient(0x80, 0x80, 0x80);
    Psx_GsSetLightMode(0);
    Psx_GsSetFogParam(&fog);
    CompareState();
    Psx_SetDispMask(0);
    Psx_GsSortClear(0, 0, 0, &table);
    Psx_DrawSync(0);
    Psx_GsDrawOt(&table);
    Gpu_SetListener(NULL);
    CompareSent("list", 0, 0);
    /* The record does not have the reset, because ResetGraph writes it directly. */
    Expect("the first word to the control port", sSent[1].words[0], 0);
    CompareSent("control", 1, 1);
    DoLoads();
    CompareVram();
    free(sText);
}

/* ---- The compare of the drawing commands ---- */

/* The cells of tools/native/gpu_record.lua. */
#define CELL 32
#define CELL_COLUMNS 24
#define CELL_COUNT 384
#define KIND_MAX 16

/* The words of a line. The result is their count. */
static int SendLine(const char *text)
{
    unsigned int word;
    int count = 0;

    while (NextWord(&text, &word)) {
        Gpu_Write(word);
        count++;
    }
    return count;
}

/* The words before the drawing command of a cell, and the bits that the test clears. */
enum { WORD_MODE = 3, WORD_MASK = 5, WORD_COMMAND = 6, WORD_COUNT = 6 + 12 };
#define DITHER 0x200u
#define TRANSPARENT 0x02000000u
#define SET_MASK 1u

typedef unsigned short Cell[CELL][CELL];

static unsigned short sExpected[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH];

static void CopyCell(Cell to, int left, int top)
{
    int y;

    for (y = 0; y < CELL; y++) {
        memcpy(to[y], &gGpuVram[top + y][left], sizeof(to[y]));
    }
}

/* Draw a command again on the first picture of its cell. */
static void DrawAgain(Cell to, const Cell start, int left, int top, const unsigned int *words, int count)
{
    int y, i;

    for (y = 0; y < CELL; y++) {
        memcpy(&gGpuVram[top + y][left], start[y], sizeof(start[y]));
    }
    for (i = 0; i < count; i++) {
        Gpu_Write(words[i]);
    }
    CopyCell(to, left, top);
}

/* 1 if IS (5 bits) is a mix of BACK and FRONT in the emulator or in the native model. With no
   dither, the emulator mixes a texture before it limits the front to 31 and before it drops
   all low bits. FRONT is the color after that, so 31 can be up to 62. In the mode 3 it also
   drops two bits of the texture first. In the modes 1 and 2 this changes no result. */
static int CanMix(int mode, int back, int front, int is)
{
    int most = front == 31 ? 62 : front, low, high;

    switch (mode) {
    case 0: low = (back + front) / 2, high = (back + most + 1) / 2; break;
    case 1: low = high = back + front; break;
    case 2: low = high = back - front; break;
    default: low = back + front / 4 - 2, high = back + most / 4; break;
    }
    low = low < 0 ? 0 : low > 31 ? 31 : low;
    high = high < 0 ? 0 : high > 31 ? 31 : high;
    return is >= low && is <= high;
}

/* The kinds open-*: the emulator uses another rule for one part of the command
   (docs/native-plan.md). Draw the command with no such part, and find a cause for each pixel
   that still has a difference. The result is the count of the pixels with no cause.

   open-line, open-dither: the emulator has no dither here, so draw with no dither.
   open-mix, open-dither: a pixel that mixes can have the colors of CanMix, and no other pixel
   can have a difference.
   open-both: the emulator uses the color of a pixel also for the next one, so the pixel
   before a wrong one is correct. */
static int CountNoCause(const char *kind, const char *text, const Cell start, int left, int top,
                        int *ditheredPixels)
{
    unsigned int words[WORD_COUNT];
    Cell drawn, plain, front;
    int isBoth = strncmp(kind, "open-both ", 10) == 0;
    int hasDither, isMixed, steps, mode, x, y, i, count = 0, noCause = 0, dithered = 0;

    while (count < WORD_COUNT && NextWord(&text, &words[count])) {
        count++;
    }
    if (count <= WORD_COMMAND || words[WORD_MODE] >> 24 != 0xE1 || words[WORD_MASK] >> 24 != 0xE6) {
        printf("ERROR: the record is not correct.\n");
        exit(2);
    }
    hasDither = (words[WORD_MODE] & DITHER) != 0;
    isMixed = (words[WORD_COMMAND] & TRANSPARENT) != 0;
    mode = (int)(words[WORD_MODE] >> 5 & 3);
    /* The dither adds -4 to 3, and one step of a color is 8. The two triangles of a quad can
       overlap, and then a pixel can mix two times. */
    steps = isMixed ? 2 : 1;
    CopyCell(drawn, left, top);
    words[WORD_MODE] &= ~DITHER;
    DrawAgain(plain, start, left, top, words, count);
    /* The colors before the mix. The highest bit tells which pixels mix. */
    words[WORD_COMMAND] &= ~TRANSPARENT;
    words[WORD_MASK] &= ~SET_MASK;
    DrawAgain(front, start, left, top, words, count);
    for (y = 0; y < CELL; y++) {
        for (x = 0; x < CELL; x++) {
            unsigned int is = plain[y][x], expected = sExpected[top + y][left + x];
            int hasCause;

            for (i = 0; i < 15; i += 5) {
                int change = (int)(drawn[y][x] >> i & 0x1F) - (int)(is >> i & 0x1F);

                Expect("the dither changes a color by too many steps", change < -steps || change > steps, 0);
            }
            dithered += drawn[y][x] != is;
            if (is == expected) {
                continue;
            }
            hasCause = ((is ^ expected) & 0x8000) == 0;
            if (isBoth) {
                hasCause = hasCause && x > 0 && plain[y][x - 1] == sExpected[top + y][left + x - 1];
            } else {
                hasCause = hasCause && isMixed && strncmp(kind, "open-line ", 10) != 0 && (front[y][x] & 0x8000);
                for (i = 0; i < 15; i += 5) {
                    int back = start[y][x] >> i & 0x1F, own = front[y][x] >> i & 0x1F;

                    hasCause = hasCause && CanMix(mode, back, own, (int)(expected >> i & 0x1F)) &&
                               CanMix(mode, back, own, (int)(is >> i & 0x1F));
                }
            }
            noCause += !hasCause;
        }
    }
    Expect("a dither that is off", !hasDither && dithered != 0, 0);
    *ditheredPixels += dithered;
    return noCause;
}

/* Compare each cell. The kinds near-* have slopes that the emulator rounds in another way,
   and the kinds open-* have a known difference (CountNoCause). In a kind with slopes, two
   pixels in 1,000 can be wrong or have no cause. In the other kinds, none can. */
static void CheckDraw(const char *path)
{
    struct {
        char name[24];
        int cells, wrongCells, wrongPixels, noCause, dithered;
    } kinds[KIND_MAX];
    Lines setup = { "setup", NULL, 0 }, draws = { "draw", NULL, 0 };
    const char *text;
    int count = 0;
    int i, x, y;

    ReadRecord(path);
    Psx_ResetGraph(0);
    memset(gGpuVram, 0, sizeof(gGpuVram));
    while ((text = NextLine(&setup)) != NULL) {
        SendLine(text);
    }
    ReadVram("end", sExpected);
    while ((text = NextLine(&draws)) != NULL) {
        int left = (draws.count - 1) % CELL_COLUMNS * CELL, top = (draws.count - 1) / CELL_COLUMNS * CELL;
        int length = (int)strcspn(++text, " ");
        int wrong = 0, wrongX = 0, wrongY = 0;
        Cell start;

        CopyCell(start, left, top);
        SendLine(text + length);
        for (i = 0; i < count && (strncmp(kinds[i].name, text, (size_t)length) != 0 || kinds[i].name[length] != '\0');
             i++) {
        }
        if (i == count) {
            if (count == KIND_MAX || length >= (int)sizeof(kinds[0].name) || draws.count > CELL_COUNT) {
                printf("ERROR: the record is not correct.\n");
                exit(2);
            }
            memset(&kinds[count], 0, sizeof(kinds[0]));
            memcpy(kinds[count++].name, text, (size_t)length);
        }
        for (y = top; y < top + CELL; y++) {
            for (x = left; x < left + CELL; x++) {
                if (gGpuVram[y][x] != sExpected[y][x] && wrong++ == 0) {
                    wrongX = x;
                    wrongY = y;
                }
            }
        }
        kinds[i].cells++;
        kinds[i].wrongPixels += wrong;
        kinds[i].wrongCells += wrong != 0;
        if (strncmp(text, "open-", 5) == 0) {
            kinds[i].noCause += CountNoCause(text, text + length, start, left, top, &kinds[i].dithered);
        } else {
            kinds[i].noCause += wrong;
            if (wrong != 0 && strncmp(text, "near-", 5) != 0) {
                printf("ERROR: %d pixels of the cell %d are wrong. The first is (%d, %d): %04x, not %04x. %.*s\n", wrong,
                       draws.count - 1, wrongX - left, wrongY - top, gGpuVram[wrongY][wrongX],
                       sExpected[wrongY][wrongX], (int)strcspn(text, "\r\n"), text);
                sErrors++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        const char *name = kinds[i].name;
        int hasSlopes = strncmp(name, "near-", 5) == 0 || strcmp(name, "open-dither") == 0 || strcmp(name, "open-both") == 0;
        int limit = hasSlopes ? kinds[i].cells * CELL * CELL / 500 : 0;

        printf("%-16s %3d commands, %3d with a difference, %5d pixels, %3d with no known cause (limit %d)\n", name,
               kinds[i].cells, kinds[i].wrongCells, kinds[i].wrongPixels, kinds[i].noCause, limit);
        Expect("too many wrong pixels", kinds[i].noCause > limit, 0);
        if (strcmp(name, "open-dither") == 0 || strcmp(name, "open-line") == 0) {
            Expect("no pixel with a dither", kinds[i].dithered == 0, 0);
        }
    }
    Expect("the count of the commands", (unsigned int)draws.count, CELL_COUNT);
    free(sText);
}

/* ---- The compare of the packets of LIBGS (tools/native/sort_record.lua) ---- */

static void CheckSort(const char *path)
{
    static GsOT_TAG tags[1];
    static unsigned int work[64];
    Lines states = { "state", NULL, 0 }, sorts = { "sort", NULL, 0 };
    GsOT table = { 0, tags, 0, 0, NULL };
    const char *text;
    unsigned int word;
    int i;

    ReadRecord(path);
    Psx_ResetGraph(0);
    Psx_GsInitGraph(320, 240, 4, 0, 0);
    text = NextLine(&states);
    if (text == NULL) {
        printf("ERROR: the record has no state.\n");
        exit(2);
    }
    word = NeedWord(&text);
    gGs.position[0] = (s16)word;
    gGs.position[1] = (s16)(word >> 16);
    for (i = GTE_PROJECTION - 2; i <= GTE_PROJECTION; i++) {
        gGteControl[i] = (int)NeedWord(&text);
    }
    while ((text = NextLine(&sorts)) != NULL) {
        unsigned int object[16];
        const char *name = ++text;
        int count, errors = sErrors;

        text += strcspn(text, " ");
        count = (int)NeedWord(&text);
        for (i = 0; i < count && i < 16; i++) {
            object[i] = NeedWord(&text);
        }
        Psx_GsSetWorkBase((u8 *)work);
        Psx_GsClearOt(0, 0, &table);
        switch (name[0]) {
        case 's': Psx_GsSortSprite((GsSPRITE *)(void *)object, &table, 0); break;
        case 'f': Psx_GsSortFastSprite((GsSPRITE *)(void *)object, &table, 0); break;
        case 'b': Psx_GsSortBoxFill((GsBOXF *)(void *)object, &table, 0); break;
        case 'l': Psx_GsSortLine(object, &table, 0); break;
        default: Psx_GsSortPoly(object, &table, 0); break;
        }
        count = (int)((unsigned int *)(void *)GsOUT_PACKET_P - work);
        for (i = 1; NextWord(&text, &word); i++) {
            if (i < count) {
                Expect("a word of a packet", work[i], word);
            }
        }
        Expect("the words of a packet", (unsigned int)count, i == 1 ? 0 : (unsigned int)i);
        if (sErrors != errors) {
            printf("  in the call %d: %.*s\n", sorts.count, (int)strcspn(name, "\r\n"), name);
        }
    }
    printf("%d calls\n", sorts.count);
    Expect("no call in the record", sorts.count == 0, 0);
    free(sText);
}

/* Send all words of the record in their order. */
static void CheckReplay(const char *path)
{
    const char *at;
    int lists = 0, loads = 0;

    ReadRecord(path);
    Psx_ResetGraph(0);
    ReadVram("start", gGpuVram);
    for (at = sText; *at != '\0'; at += strcspn(at, "\n"), at += *at == '\n') {
        if (strncmp(at, "list ", 5) == 0) {
            SendLine(at + 5);
            lists++;
        } else if (strncmp(at, "load ", 5) == 0) {
            DoLoad(at + 5);
            loads++;
        } else if (strncmp(at, "control ", 8) == 0) {
            Gpu_Control((unsigned int)strtoul(at + 8, NULL, 16));
        }
    }
    printf("%d lists and %d images\n", lists, loads);
    Expect("no list in the record", lists == 0, 0);
    CompareVram();
    free(sText);
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 2 && strcmp(argv[1], "state") == 0) {
        CheckState();
    } else if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        Stop(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "record") == 0) {
        CheckRecord(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "draw") == 0) {
        CheckDraw(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "replay") == 0) {
        CheckReplay(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "sort") == 0) {
        CheckSort(argv[2]);
    } else {
        printf("Use: picture-test us|jp state | stop CASE | record FILE | draw FILE | replay FILE | sort FILE\n");
        return 2;
    }
    if (sErrors != 0) {
        printf("%d errors.\n", sErrors);
        return 1;
    }
    printf("The picture part is correct.\n");
    return 0;
}

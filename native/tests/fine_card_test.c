/*
 * The test of the fine pictures on the graphics card (native/platform/fine_card.h).
 *
 *     fine-card-test vulkan|direct3d12|automatic [--pictures FOLDER]
 *
 * It makes commands of the PS1 from random numbers, which are the same in each run. The CPU (gpu.c) and the card draw them, and
 * the test compares the pixels. Each case has a kind of commands, and a limit for the part of the pixels that can be
 * different. The commands with no polygon are the same, but for a pixel with many mixes. The two sides round the edges of a polygon in different
 * ways. With no graphics card, the result is 77. The test needs no disc. FOLDER gets the pictures of the cases with an error.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "fine_card.h"
#include "gpu.h"
#include "platform.h"
#include "workers.h"

#define WORDS_MAX 0x10000
#define SEQUENCE 4 /* the pictures of a case. The later ones can start from the first ones */
#define MIXES_MAX 4

enum {
    BOXES = 1,
    SPRITES = 2,
    FLAT = 4,       /* polygons with no texture */
    TEXTURED = 8,   /* polygons with a texture */
    LINES = 16,
    MASKS = 32,
    COPIES = 64,    /* in the VRAM */
    MIXES = 128,    /* Gpu_MixColumn */
    OLD = 256,      /* the picture starts from an older one */
    FROM_VRAM = 512,
    KEPT = 1024,    /* the kept sides */
    AREAS = 2048,
    WINDOWS = 4096, /* the texture window */
};

typedef struct {
    const char *name;
    int kinds, scale, sides, columns;
    double limit; /* the most pixels with another color, in 100 */
} Case;

static const Case sCases[] = {
    { "boxes", BOXES | AREAS, 3, 53, 53, 0.01 },
    { "sprites", SPRITES | AREAS | WINDOWS, 4, 53, 53, 0.01 },
    { "lines", LINES | BOXES | AREAS, 2, 53, 53, 0.01 },
    { "masks", MASKS | BOXES | SPRITES | LINES | FROM_VRAM, 3, 40, 40, 0.01 },
    { "copies", COPIES | SPRITES | BOXES, 2, 0, 0, 0.01 },
    { "mixes", MIXES | BOXES | SPRITES, 5, 53, 53, 0.01 },
    { "older", OLD | BOXES | SPRITES, 3, 53, 53, 0.05 }, /* the mixes of two pictures are one over the other */
    { "vram", FROM_VRAM | KEPT | BOXES, 6, 120, 120, 0.01 },
    { "small sides", KEPT | BOXES | SPRITES, 3, 40, 53, 0.01 },
    { "large sides", KEPT | BOXES | SPRITES, 3, 120, 53, 0.01 },
    { "flat", FLAT, 3, 53, 53, 0.5 },
    { "textured", TEXTURED | WINDOWS, 4, 53, 53, 0.5 },
    { "all", BOXES | SPRITES | FLAT | TEXTURED | LINES | MASKS | COPIES | MIXES | KEPT | AREAS | WINDOWS, 3, 53, 53, 0.5 },
    { "largest", BOXES | SPRITES | FLAT | TEXTURED | KEPT, 9, 120, 120, 0.5 },
};

typedef struct {
    int x, y, height, from;
    double part;
    int at; /* the word after it */
} MixJob;

typedef struct {
    unsigned int words[WORDS_MAX];
    int count, line, buffer, from;
    MixJob mixes[MIXES_MAX];
    int mixCount;
} Picture;

/* fine_card.c uses it in the thread of the renderer. */
void Renderer_Stop(const char *format, ...)
{
    printf("FAIL %s\n", format);
    exit(1);
}

static Picture sPictures[SEQUENCE];
static unsigned short sVram[GPU_VRAM_HEIGHT][GPU_VRAM_WIDTH], sSides[GPU_VRAM_HEIGHT][2 * GPU_SIDE_MAX];
static unsigned short sKept[GPU_KEPT_LINES][2 * GPU_SIDE_MAX];
static unsigned int *sModel[SEQUENCE], *sCard;
static unsigned int sSeed;

/* 0 to COUNT - 1 */
static int Random(int count)
{
    sSeed = sSeed * 1664525u + 1013904223u;
    return (int)((sSeed >> 8) % (unsigned int)count);
}

static void Put(Picture *picture, unsigned int word)
{
    if (picture->count == WORDS_MAX) {
        Platform_Stop("The test has too many words.");
    }
    picture->words[picture->count++] = word;
}

static unsigned int Color(void)
{
    return (unsigned int)Random(0x1000000);
}

static unsigned int Place(const Case *test, int spread)
{
    double x = Random(GPU_PICTURE_WIDTH + 2 * test->sides + 2 * spread) - test->sides - spread + Random(32) / 32.0;
    double y = Random(GPU_PICTURE_HEIGHT + 2 * spread) - spread + Random(32) / 32.0;

    return Gpu_FinePlace(x, y);
}

static unsigned int NearPlace(unsigned int place, int size)
{
    int x = (int)((place & 0x7FF) ^ 0x400) - 0x400, y = (int)((place >> 16 & 0x7FF) ^ 0x400) - 0x400;

    return Gpu_FinePlace(x + Random(2 * size) - size + Random(32) / 32.0, y + Random(2 * size) - size + Random(32) / 32.0);
}

/* The page is not in the picture, but its palette can be all over the VRAM. */
static unsigned int Page(void)
{
    return (unsigned int)((5 + Random(11)) | Random(2) << 4 | Random(4) << 5 | Random(3) << 7);
}

static void PutSettings(Picture *picture, const Case *test)
{
    const unsigned int line = (unsigned int)picture->line;

    if ((test->kinds & AREAS) && Random(3) == 0) {
        unsigned int left = (unsigned int)Random(200), top = (unsigned int)Random(150);

        Put(picture, 0xE3000000u | (line + top) << 10 | left);
        Put(picture, 0xE4000000u | (line + top + (unsigned int)Random(90)) << 10 | (left + (unsigned int)Random(120)));
    } else if ((test->kinds & AREAS) && test->sides != 0 && Random(4) == 0) {
        Put(picture, 0xE3000000u | line << 10 | GPU_AREA_LEFT | (unsigned int)(1024 - test->sides + Random(20)));
        Put(picture, 0xE4000000u | (line + 200) << 10 | (unsigned int)Random(300));
    } else {
        Put(picture, 0xE3000000u | line << 10);
        Put(picture, 0xE4000000u | (line + 239) << 10 | 319);
    }
    Put(picture, 0xE5000000u | line << 11);
    Put(picture, 0xE1000000u | (unsigned int)Random(2) << 9 | Page());
    Put(picture, 0xE2000000u | (test->kinds & WINDOWS && Random(2) ? Color() & 0xFFFFF : 0));
    Put(picture, 0xE6000000u | (test->kinds & MASKS ? (unsigned int)Random(4) : 0));
}

static void PutPolygon(Picture *picture, const Case *test, int hasTexture)
{
    int isShaded = Random(2), isQuad = Random(2), count = isQuad ? 4 : 3, i;
    unsigned int first = Place(test, 10), u = (unsigned int)Random(200), v = (unsigned int)Random(200);

    for (i = 0; i < count; i++) {
        unsigned int code = i > 0 ? 0 : 0x20u | (unsigned int)(isShaded << 4 | isQuad << 3 | hasTexture << 2 | Random(2) << 1 |
                                                             (hasTexture ? Random(2) : 0));

        if (i == 0 || isShaded) {
            Put(picture, code << 24 | Color());
        }
        Put(picture, i == 0 ? first : NearPlace(first, 60));
        if (hasTexture) {
            unsigned int uv = (u + (unsigned int)Random(40)) | (v + (unsigned int)Random(40)) << 8;

            Put(picture, uv | (i == 0 ? (unsigned int)Random(0x8000) : i == 1 ? Page() : 0) << 16);
        }
    }
}

static void PutCommand(Picture *picture, const Case *test)
{
    int kind;

    do {
        kind = 1 << Random(8);
    } while (!(test->kinds & kind));
    switch (kind) {
    case BOXES:
        if (Random(8) == 0) { /* a flash over all of the picture */
            Put(picture, 0x62000000u | (Color() & 0x3F3F3F));
            Put(picture, 0);
            Put(picture, 240u << 16 | 320u);
            break;
        }
        Put(picture, 0x60000000u | (unsigned int)Random(2) << 25 | Color());
        Put(picture, Place(test, 20));
        Put(picture, (unsigned int)Random(80) << 16 | (unsigned int)Random(100));
        break;
    case SPRITES: {
        int size = Random(4);

        Put(picture, 0x64000000u | (unsigned int)(size << 27) | (unsigned int)Random(4) << 24 | Color());
        Put(picture, Place(test, 20));
        Put(picture, (unsigned int)Random(0x8000) << 16 | (unsigned int)Random(0x10000));
        if (size == 0) {
            Put(picture, (unsigned int)Random(80) << 16 | (unsigned int)Random(100));
        }
        break;
    }
    case FLAT: PutPolygon(picture, test, 0); break;
    case TEXTURED: PutPolygon(picture, test, 1); break;
    case LINES: {
        unsigned int first = Place(test, 10);
        int isShaded = Random(2);

        Put(picture, 0x40000000u | (unsigned int)(isShaded << 28) | (unsigned int)Random(2) << 25 | Color());
        Put(picture, first);
        if (isShaded) {
            Put(picture, Color());
        }
        Put(picture, NearPlace(first, 50));
        break;
    }
    case MASKS: PutSettings(picture, test); break;
    case COPIES: {
        unsigned int size = (unsigned int)(1 + Random(100)) << 16 | (unsigned int)(1 + Random(100));
        unsigned int from = (unsigned int)Random(400) << 16 | (unsigned int)Random(900);

        Put(picture, 0x80000000u);
        Put(picture, from);
        Put(picture, Random(3) == 0 ? from : (unsigned int)Random(400) << 16 | (unsigned int)(320 + Random(600)));
        Put(picture, size);
        break;
    }
    case MIXES:
        if (picture->mixCount < MIXES_MAX && Random(4) == 0) {
            MixJob *mix = &picture->mixes[picture->mixCount++];

            mix->x = Random(300);
            mix->y = Random(200);
            mix->height = 1 + Random(39);
            mix->from = mix->x + 1;
            mix->part = Random(1000) / 1000.0;
            mix->at = picture->count;
        }
        break;
    default: break;
    }
}

static unsigned short RandomPixel(void)
{
    return Random(5) == 0 ? 0 : (unsigned short)Random(0x10000);
}

/* The pictures have few commands: the card keeps more bits of a mix, so many mixes at one place are different by design. */
static void MakeCase(const Case *test, int number)
{
    int x, y, i, k;

    sSeed = (unsigned int)number * 7919u + 17;
    for (y = 0; y < GPU_VRAM_HEIGHT; y++) {
        for (x = 0; x < GPU_VRAM_WIDTH; x++) {
            sVram[y][x] = RandomPixel();
        }
        for (x = 0; x < 2 * GPU_SIDE_MAX; x++) {
            sSides[y][x] = RandomPixel();
        }
    }
    for (y = 0; y < GPU_KEPT_LINES; y++) {
        for (x = 0; x < 2 * GPU_SIDE_MAX; x++) {
            sKept[y][x] = RandomPixel();
        }
    }
    for (i = 0; i < SEQUENCE; i++) {
        Picture *picture = &sPictures[i];

        picture->count = picture->mixCount = 0;
        picture->line = i & 1 ? 240 : 0;
        picture->buffer = i == 3 ? 2 : i & 1;
        picture->from = test->kinds & FROM_VRAM ? GPU_FINE_VRAM : (test->kinds & OLD) && i >= 2 ? i & 1 : GPU_FINE_BLACK;
        PutSettings(picture, test);
        if (picture->from == GPU_FINE_BLACK) {
            Put(picture, 0x02000000u | Color());
            Put(picture, (unsigned int)picture->line << 16);
            Put(picture, 240u << 16 | 320u);
        }
        for (k = 0; k < 60; k++) {
            if (Random(6) == 0) {
                PutSettings(picture, test);
            }
            PutCommand(picture, test);
        }
    }
}

static void LoadGpu(const Case *test)
{
    GpuSettings settings;

    memset(&settings, 0, sizeof(settings));
    settings.sides = test->sides;
    settings.keptSides = test->sides;
    settings.showsKept = (test->kinds & KEPT) != 0;
    memcpy(gGpuVram, sVram, sizeof(sVram));
    memcpy(gGpuSides, sSides, sizeof(sSides));
    Gpu_SetKeptSides(sKept, test->sides);
    Gpu_SetSettings(&settings);
}

static void DrawPicture(const Case *test, const Picture *picture)
{
    int i, mix = 0;

    LoadGpu(test);
    Gpu_SetFineScale(test->scale);
    Gpu_StartFine(picture->line, picture->buffer, picture->from, test->columns);
    for (i = 0; i <= picture->count; i++) {
        for (; mix < picture->mixCount && picture->mixes[mix].at == i; mix++) {
            const MixJob *job = &picture->mixes[mix];

            Gpu_MixColumn(job->x, job->y, job->height, job->from, job->part);
        }
        if (i < picture->count) {
            Gpu_Write(picture->words[i]);
        }
    }
    Gpu_EndFine();
}

/* The visible pixels of the model, as 0x00BBGGRR with 5 bits for each color. It is black after its sides. */
static void KeepModel(const Case *test, unsigned int *to)
{
    int sides = SDL_min(test->sides, test->columns), scale = test->scale, x, y;
    int width = (GPU_PICTURE_WIDTH + 2 * test->columns) * scale;

    for (y = 0; y < GPU_PICTURE_HEIGHT * scale; y++) {
        const unsigned short *row = Gpu_FineRow(y) + (GPU_SIDE_MAX - test->columns) * scale;

        for (x = 0; x < width; x++) {
            int column = x - test->columns * scale;

            *to++ = column < -sides * scale || column >= (GPU_PICTURE_WIDTH + sides) * scale ? 0 : row[x];
        }
    }
}

static void WritePicture(const char *folder, const Case *test, int number, int isCard, const unsigned int *pixels)
{
    int width = (GPU_PICTURE_WIDTH + 2 * test->columns) * test->scale, height = GPU_PICTURE_HEIGHT * test->scale, x, y;
    SDL_Surface *surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_XRGB8888);
    char path[1024];

    for (y = 0; y < height; y++) {
        Uint32 *line = (Uint32 *)(void *)((Uint8 *)surface->pixels + y * surface->pitch);

        for (x = 0; x < width; x++, pixels++) {
            line[x] = isCard ? *pixels : (*pixels & 0x1F) << 19 | (*pixels >> 5 & 0x1F) << 11 | (*pixels >> 10 & 0x1F) << 3;
        }
    }
    SDL_snprintf(path, sizeof(path), "%s/%s-%d-%s.bmp", folder, test->name, number, isCard ? "card" : "model");
    SDL_SaveBMP(surface, path);
    SDL_DestroySurface(surface);
}

/* The part of the pixels, in 100, with a color that is more than one step of the PS1 (of 32) from that of the model. */
static double Compare(const Case *test, const unsigned int *model, const unsigned int *card)
{
    size_t count = (size_t)((GPU_PICTURE_WIDTH + 2 * test->columns) * test->scale) * (size_t)(GPU_PICTURE_HEIGHT * test->scale);
    size_t wrong = 0, i;

    for (i = 0; i < count; i++) {
        int k;

        for (k = 0; k < 3; k++) {
            int a = (int)(model[i] >> k * 5 & 0x1F) * 255, b = (int)(card[i] >> (16 - k * 8) & 0xFF) * 31;

            if (SDL_abs(a - b) > 255 + 31) {
                wrong++;
                break;
            }
        }
    }
    return (double)wrong * 100 / (double)count;
}

static int RunCase(const Case *test, int number, const char *folder)
{
    int failures = 0, i;

    MakeCase(test, number);
    Gpu_SetFineDrawer(NULL);
    for (i = 0; i < SEQUENCE; i++) {
        DrawPicture(test, &sPictures[i]);
        KeepModel(test, sModel[i]);
    }
    Gpu_SetFineDrawer(FineCard_Drawer());
    for (i = 0; i < SEQUENCE; i++) {
        FineTexture *texture;
        double wrong;

        DrawPicture(test, &sPictures[i]);
        texture = Gpu_TakeFineTexture(NULL);
        if (texture == NULL || !FineCard_Read(texture, sCard)) {
            printf("FAIL %s, picture %d: the card has no picture\n", test->name, i);
            return 1;
        }
        FineCard_Release(texture);
        wrong = Compare(test, sModel[i], sCard);
        printf("%s %s, picture %d: %.4f %% of the pixels are different. The limit is %.2f %%\n",
               wrong > test->limit ? "FAIL" : "ok", test->name, i, wrong, test->limit);
        if (wrong > test->limit) {
            failures++;
            if (folder != NULL) {
                WritePicture(folder, test, i, 0, sModel[i]);
                WritePicture(folder, test, i, 1, sCard);
            }
        }
    }
    return failures;
}

/* After an error, the next picture comes from the CPU. */
static int TestFailure(void)
{
    const Case *test = &sCases[0];
    int ok;

    MakeCase(test, 0);
    DrawPicture(test, &sPictures[0]);
    FineCard_Release(Gpu_TakeFineTexture(NULL));
    FineCard_Fail("the test asked for it");
    DrawPicture(test, &sPictures[0]);
    ok = Gpu_FineDrawer() == NULL && Gpu_TakeFineTexture(NULL) == NULL && Gpu_FineRow(0) != NULL;
    printf("%s the CPU draws after an error of the card\n", ok ? "ok" : "FAIL");
    return !ok;
}

int main(int argc, char **argv)
{
    const char *name = argc > 1 ? argv[1] : "automatic";
    const char *folder = argc > 3 && strcmp(argv[2], "--pictures") == 0 ? argv[3] : NULL;
    Graphics graphics = strcmp(name, "vulkan") == 0       ? GRAPHICS_VULKAN
                        : strcmp(name, "direct3d12") == 0 ? GRAPHICS_DIRECT3D12
                                                          : GRAPHICS_AUTOMATIC;
    size_t bytes = (size_t)(GPU_FINE_COLUMNS * GPU_SCALE_MAX) * (size_t)(GPU_PICTURE_HEIGHT * GPU_SCALE_MAX) * sizeof(*sCard);
    int failures = 0, i;

    setvbuf(stdout, NULL, _IONBF, 0);
    SDL_SetMainReady();
    if (!SDL_Init(SDL_INIT_VIDEO)) { /* a computer with no screen */
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    }
    if (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_Init(SDL_INIT_VIDEO)) {
        printf("skip: SDL cannot start: %s\n", SDL_GetError());
        return 77;
    }
    if (!FineCard_Start(graphics, false)) {
        printf("skip: this computer has no graphics card for %s: %s\n", name, SDL_GetError());
        return 77;
    }
    printf("%s: %s\n", FineCard_Interface(), FineCard_Name());
    Workers_Start();
    Gpu_SetRunner(Workers_Run);
    sCard = malloc(bytes);
    for (i = 0; i < SEQUENCE; i++) {
        sModel[i] = malloc(bytes);
        if (sCard == NULL || sModel[i] == NULL) {
            Platform_Stop("There is not sufficient memory for the test.");
        }
    }
    for (i = 0; i < (int)SDL_arraysize(sCases); i++) {
        failures += RunCase(&sCases[i], i, folder);
    }
    failures += TestFailure();
    FineCard_Close();
    return failures != 0;
}

/*
 * The dragon gallery (gallery.h).
 *
 * The program draws each form two times, on black and on white. A pixel that is the same in the two
 * pictures is opaque. The difference of the others gives the opacity. A part that adds its color to the
 * background has a different value for each color. The smallest difference keeps the hue of the part.
 */
#include <stdio.h>
#include <stdlib.h>

#include "display.h"
#include "gallery.h"
#include "gpu.h"
#include "platform.h"

#define SPECIES_COUNT 20 /* the rows of gDragonFiles: 0 to 9 raised, 10 to 19 wild */
#define WILD 10
/* The screen of the game. */
#define PART_COLUMNS 320
#define PART_LINES 240
#define PARTS (GALLERY_SCALE * GALLERY_SCALE)

typedef struct {
    int species, form;
} Pick;

static const GalleryGame *sGame;
static const char *sFolder;
static int sMotion;
static int sFamily = -1; /* all */
static DisplayPicture sPictures[2];

/* The discs have no files for the rows 4 and 7. The form 0 has the file of the form 1. A wild dragon
   has its own files from the form 3 (docs/battle-files.md). */
static int HasFiles(int family)
{
    return family != 4 && family != 7;
}

static int IsForm(const Pick *pick)
{
    int family = pick->species % WILD;

    return HasFiles(family) && (sFamily < 0 || family == sFamily) && pick->form >= (pick->species < WILD ? 1 : 3);
}

static void Next(Pick *pick)
{
    do {
        if (++pick->form > 10) {
            pick->form = 0;
            pick->species++;
        }
    } while (pick->species < SPECIES_COUNT && !IsForm(pick));
}

static void Put32(unsigned char *place, unsigned int value)
{
    int i;

    for (i = 0; i < 4; i++) {
        place[i] = (unsigned char)(value >> i * 8);
    }
}

static void MakePath(char *path, size_t size, const Pick *pick, const char *type)
{
    if (snprintf(path, size, "%s/dragon-%d-%s-%02d.%s", sFolder, pick->species % WILD,
                 pick->species < WILD ? "raised" : "wild", pick->form, type) >= (int)size) {
        Platform_Stop("The name of the folder %s is too long.", sFolder);
    }
}

static void Write(const Pick *pick)
{
    static unsigned char pixels[DISPLAY_HEIGHT_MAX * DISPLAY_WIDTH_MAX][4];
    const DisplayPicture *black = &sPictures[0], *white = &sPictures[1];
    unsigned char header[54] = { 'B', 'M' };
    size_t size = (size_t)black->width * (size_t)black->height * 4;
    char path[1024];
    FILE *file;
    int x, y, i, n = 0;

    for (y = black->height - 1; y >= 0; y--) {
        for (x = 0; x < black->width; x++, n++) {
            int least = 255, opacity;

            for (i = 0; i < 3; i++) {
                int step = white->pixels[y][x][i] - black->pixels[y][x][i];

                least = step < least ? step : least;
            }
            opacity = 255 - least;
            for (i = 0; i < 3; i++) {
                int part = opacity == 0 ? 0 : black->pixels[y][x][i] * 255 / opacity;

                pixels[n][2 - i] = (unsigned char)(part > 255 ? 255 : part);
            }
            pixels[n][3] = (unsigned char)opacity;
        }
    }
    Put32(&header[2], (unsigned int)(sizeof(header) + size));
    Put32(&header[10], sizeof(header));
    Put32(&header[14], 40);
    Put32(&header[18], (unsigned int)black->width);
    Put32(&header[22], (unsigned int)black->height);
    Put32(&header[26], 32u << 16 | 1);
    MakePath(path, sizeof(path), pick, "bmp");
    file = fopen(path, "wb");
    if (file == NULL || fwrite(header, sizeof(header), 1, file) != 1 || fwrite(pixels, size, 1, file) != 1 ||
        fclose(file) != 0) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
}

/* The game drew a part in the buffer that the screen does not show. Copy it to its place. */
static void ReadPart(DisplayPicture *picture, int column, int line)
{
    const GpuDisplay *display = Gpu_GetDisplay();
    int top = display->y == 0 ? PART_LINES : 0;
    int x, y, i;

    picture->width = PART_COLUMNS * GALLERY_SCALE;
    picture->height = PART_LINES * GALLERY_SCALE;
    for (y = 0; y < PART_LINES; y++) {
        for (x = 0; x < PART_COLUMNS; x++) {
            for (i = 0; i < 3; i++) {
                unsigned int color = gGpuVram[top + y][x] >> i * 5 & 0x1F;

                picture->pixels[line * PART_LINES + y][column * PART_COLUMNS + x][i] =
                    (unsigned char)(color << 3 | color >> 2);
            }
        }
    }
}

/* The next picture of the file of --gallery-motion. */
static void WriteNext(const Pick *pick, int number, int last)
{
    static FILE *file;
    static char path[1024];
    int y, ok = 1;

    if (number == 0) {
        MakePath(path, sizeof(path), pick, "rgb");
        file = fopen(path, "wb");
    }
    for (y = 0; y < sPictures[0].height && file != NULL && ok; y++) {
        ok = fwrite(sPictures[0].pixels[y], (size_t)sPictures[0].width * 3, 1, file) == 1;
    }
    if (file == NULL || !ok || (number == last && fclose(file) != 0)) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
}

/* One pass draws one part, and the next pass reads it. A still needs two pictures, on black and on
   white. A motion needs one for each picture of the animation. */
static void Frame(void)
{
    static const unsigned char black[3] = { 0, 0, 0 }, white[3] = { 255, 255, 255 }, back[3] = { 56, 64, 80 };
    static Pick pick = { 0, 0 };
    static int part, number, count, length;

    if (length != 0) {
        ReadPart(&sPictures[sMotion ? 0 : number], part % GALLERY_SCALE, part / GALLERY_SCALE);
        if (++part == PARTS) {
            part = 0;
            if (sMotion) {
                WriteNext(&pick, number, length - 1);
            } else if (number == length - 1) {
                Write(&pick);
            }
            number++;
        }
    }
    if (number == length) {
        count += length != 0;
        number = 0;
        Next(&pick);
        if (pick.species == SPECIES_COUNT) {
            printf("%d files are in the folder %s.\n", count, sFolder);
            exit(0);
        }
        sGame->load(pick.species, pick.form);
        length = sGame->set_motion(0);
        if (length < 1) {
            Platform_Stop("The form %d of the species %d has no idle animation.", pick.form, pick.species);
        }
        if (!sMotion) {
            length = 2;
        }
    }
    sGame->draw_part(sMotion ? number : 0, part % GALLERY_SCALE, part / GALLERY_SCALE,
                sMotion ? back : number == 0 ? black : white);
}

int Gallery_SelectFamily(const char *family)
{
    if (family == NULL) {
        return 1;
    }
    if (family[0] < '0' || family[0] > '9' || family[1] != '\0' || !HasFiles(family[0] - '0')) {
        return 0;
    }
    sFamily = family[0] - '0';
    return 1;
}

void Gallery_Start(const GalleryGame *game, const char *folder, int motion)
{
    sGame = game;
    sFolder = folder;
    sMotion = motion;
    game->take_over(Frame);
}

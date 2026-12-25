/*
 * LIBGPU: the text of the developers (FntLoad, FntOpen, FntPrint, FntFlush).
 *
 * The behavior was read from the object FONT of LIBGPU in the US exe. The JP code is
 * the same. The picture of the letters is in the exe on the disc, so the program reads
 * it there. The same picture is on the two discs.
 *
 * Left out: a window with a background, and a window with no width. The game uses
 * neither of them, and FntOpen stops the program.
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "disc_image.h"
#include "disc_version.h"
#include "libgpu.h"
#include "libgpu_font.h"
#include "platform.h"
#include "ps1_addr.h"
#include "sha1.h"

void Psx_FntLoad(int x, int y);
int Psx_FntOpen(int x, int y, int w, int h, int background, int count);
void Psx_SetDumpFnt(int window);
int Psx_FntPrint(const char *format, ...);
unsigned int *Psx_FntFlush(int window);

/* The CLUT and the picture in the exe. The two discs have the same bytes, at another address. */
#define FONT_PICTURE 0x200 /* from the CLUT to the picture: 128 x 32 pixels of 4 bits */
#define FONT_SHA1 "526e0e80c1afdc5d0f07110d807eb33c8e594091"

#define WINDOW_MAX 8
#define LETTER_MAX 1024 /* in all windows */
#define LETTER_SIZE 8

typedef struct {
    unsigned int tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} Letter;

typedef struct {
    int x, y, w, h;
    unsigned int mode[3]; /* a packet: the texture page and the texture window */
    int room;             /* the largest count of letters */
    Letter *letters;
    char *text;           /* null: the window is not open */
    int count;            /* the letters that FntPrint wrote */
} Window;

static Window sWindows[WINDOW_MAX];
static int sWindowCount;
static int sDefault; /* the window for FntPrint, and for FntFlush(-1) */
static Letter sLetters[LETTER_MAX];
/* The library has one byte less, so the last zero of a full window goes to the next one. */
static char sText[LETTER_MAX + 1];
static int sLetterCount;
static u16 sPage, sClut;

static void CopyFont(int sector, unsigned int from, unsigned char *font)
{
    unsigned char data[DISC_SECTOR_SIZE];
    unsigned int i;

    for (i = 0; i < FONT_SIZE; i++, from++) {
        if (i == 0 || from % DISC_SECTOR_SIZE == 0) {
            Disc_ReadSector(sector + (int)(from / DISC_SECTOR_SIZE), data);
        }
        font[i] = data[from % DISC_SECTOR_SIZE];
    }
}

/* The start of an exe on a PS1 disc has one sector: the address of the code is there. */
void Font_Read(unsigned char *font)
{
    unsigned char sector[DISC_SECTOR_SIZE];
    char sum[41];
    DiscFile file;
    Sha1 sha;
    const char *name = Disc_IsCache() ? DISC_FONT_FILE : Version_Get()->boot_file;
    unsigned int address = Version_Get()->font_address;
    unsigned int load, from = 0;

    if (!Disc_FindFile(name, &file)) {
        Platform_Stop("The disc does not have the file %s.", name);
    }
    if (!Disc_IsCache()) {
        Disc_ReadSector(file.sector, sector);
        load = sector[0x18] | (unsigned int)sector[0x19] << 8 | (unsigned int)sector[0x1A] << 16 |
               (unsigned int)sector[0x1B] << 24;
        from = address - load + DISC_SECTOR_SIZE;
        if (load > address) {
            from = file.size;
        }
    }
    if (from + FONT_SIZE > file.size) {
        Platform_Stop("The file %s of this disc is not the one that this program knows.", name);
    }
    CopyFont(file.sector, from, font);
    Sha1Start(&sha);
    Sha1Add(&sha, font, FONT_SIZE);
    Sha1End(&sha, sum);
    if (strcmp(sum, FONT_SHA1) != 0) {
        Platform_Stop("The file %s of this disc is not the one that this program knows.", name);
    }
}

/* Put the picture of the letters at X, Y in the VRAM. This closes all windows. */
void Psx_FntLoad(int x, int y)
{
    static union {
        unsigned char bytes[FONT_SIZE];
        unsigned int words[FONT_SIZE / 4];
    } font;
    RECT clut = { (s16)x, (s16)(y + 0x80), 16, 1 };
    RECT picture = { (s16)x, (s16)y, 128 / 4, 32 };

    Font_Read(font.bytes);
    Psx_LoadImage(&clut, font.words);
    sClut = Psx_GetClut(x, y + 0x80);
    Psx_LoadImage(&picture, &font.words[FONT_PICTURE / 4]);
    sPage = Psx_GetTPage(0, 0, x, y);
    sWindowCount = 0;
    memset(sWindows, 0, sizeof(sWindows));
}

/* Open a window for COUNT letters. The result is its number, or -1. */
int Psx_FntOpen(int x, int y, int w, int h, int background, int count)
{
    Window *window;
    int i;

    if (sWindowCount >= WINDOW_MAX) {
        return -1;
    }
    if (background != 0 || w == 0) {
        Platform_Stop("The game called FntOpen with the width %d and the background %d. "
                      "The native build does not have this.", w, background);
    }
    if (sWindowCount == 0) {
        sLetterCount = 0;
    }
    if (sLetterCount + count > LETTER_MAX) {
        count = LETTER_MAX - sLetterCount;
    }
    window = &sWindows[sWindowCount];
    window->x = (s16)x;
    window->y = (s16)y;
    window->w = (s16)w;
    window->h = (s16)h;
    window->mode[0] = 2u << 24;
    window->mode[1] = 0xE1000000u | (sPage & 0x9FFu);
    window->mode[2] = 0xE2000000u;
    window->room = count;
    window->letters = &sLetters[sLetterCount];
    window->text = &sText[sLetterCount];
    window->text[0] = '\0';
    window->count = 0;
    for (i = 0; i < count; i++) {
        window->letters[i].tag = 3u << 24;
        window->letters[i].code = 0x74;
        window->letters[i].clut = sClut;
    }
    sLetterCount += count;
    return sWindowCount++;
}

void Psx_SetDumpFnt(int window)
{
    if (window >= 0 && window < sWindowCount) {
        sDefault = window;
    }
}

/* Add one letter. The result is 0 if the window is full. */
static int AddLetter(Window *window, char letter)
{
    if (window->count >= window->room) {
        return 0;
    }
    window->text[window->count++] = letter;
    return 1;
}

/*
 * Add a text to the default window. The result is the count of the letters in the
 * window, or -1 if it is full. The formats are %d, %x, %X (the same as %x), %c, %s and
 * %%, with a width and with zeros before a hexadecimal number.
 *
 * On the PS1 the first argument can also be the number of a window. The game does not
 * use that form.
 */
int Psx_FntPrint(const char *format, ...)
{
    Window *window = &sWindows[sDefault];
    va_list arguments;
    int full = 0;

    if (window->text == NULL) {
        return -1;
    }
    va_start(arguments, format);
    for (; *format != '\0' && !full; format++) {
        char number[16];
        const char *part = number;
        int zeros, length, width = 0;

        if (*format != '%' || *++format == '%') {
            full = !AddLetter(window, *format);
            continue;
        }
        zeros = *format == '0';
        for (; *format >= '0' && *format <= '9'; format++) {
            width = width * 10 + *format - '0';
        }
        switch (*format) {
        case 'd':
            length = snprintf(number, sizeof(number), "%d", va_arg(arguments, int));
            zeros = 0;
            break;
        case 'x':
        case 'X':
            length = snprintf(number, sizeof(number), "%X", va_arg(arguments, unsigned int));
            break;
        case 'c':
            number[0] = (char)va_arg(arguments, int);
            length = 1;
            zeros = 0;
            break;
        case 's':
            part = va_arg(arguments, const char *);
            length = (int)strlen(part);
            zeros = 0;
            break;
        default:
            Platform_Stop("The game called FntPrint with the format %%%c. The library does not have it.", *format);
        }
        for (; width > length && !full; width--) {
            full = !AddLetter(window, zeros ? '0' : ' ');
        }
        for (; length > 0 && !full; length--) {
            full = !AddLetter(window, *part++);
        }
    }
    va_end(arguments);
    if (full) {
        return -1;
    }
    window->text[window->count] = '\0';
    return window->count;
}

/* Draw the text of one window, and make the window empty. The text "~c" with three
   digits sets the color. The result is the first packet, or null for no window. */
unsigned int *Psx_FntFlush(int number)
{
    Window *window;
    Letter *letter;
    const char *at;
    int color[3] = { 0x80, 0x80, 0x80 };
    int x, y, left, i;

    if (number < 0 || number >= sWindowCount) {
        number = sDefault;
    }
    window = &sWindows[number];
    if (window->text == NULL) {
        return NULL;
    }
    PACKET_SET_LINK(window->mode[0], PS1_LINK_END);
    letter = window->letters;
    x = window->x;
    y = window->y;
    for (at = window->text, left = window->room; *at != '\0' && left > 0; at++, left--) {
        int newLine = 0;

        if (*at == '~') {
            if (*++at == 'c') {
                for (i = 0; i < 3; i++) {
                    color[i] = (*++at - '0') * 16;
                }
            }
            if (*at == '\0') {
                break; /* the library reads after the end of the text here */
            }
            continue;
        }
        if (*at == '\n') {
            newLine = 1;
        } else {
            if (*at == '\t') {
                x += 4 * LETTER_SIZE;
            } else {
                if (*at != ' ') {
                    /* The picture has 16 letters in a line, and no small letters. */
                    int place = *at >= 'a' && *at <= 'z' ? *at - 0x40 : *at - 0x20;

                    letter->u = (u8)(place % 16 * LETTER_SIZE);
                    letter->v = (u8)(place / 16 * LETTER_SIZE);
                    letter->x = (s16)x;
                    letter->y = (s16)y;
                    letter->r = (u8)color[0];
                    letter->g = (u8)color[1];
                    letter->b = (u8)color[2];
                    Psx_AddPrim(window->mode, letter++);
                }
                x += LETTER_SIZE;
            }
            newLine = x >= window->x + window->w;
        }
        if (newLine) {
            x = window->x;
            y += LETTER_SIZE;
            if (y >= window->y + window->h) {
                break;
            }
        }
    }
    LibGpu_DrawOTag(window->mode);
    window->text[0] = '\0';
    window->count = 0;
    return window->mode;
}

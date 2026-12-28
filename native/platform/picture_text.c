/*
 * Our own words in a picture (picture_text.h).
 */
#include <string.h>

#include "picture_text.h"
#include "ui_font.h"

static const PictureColor sShadow = { { 16, 20, 30 } };

static const char *Letter(char c)
{
    int i = (unsigned char)c - UI_FONT_FIRST;

    return sFontLetters[i >= 0 && i <= UI_FONT_LAST - UI_FONT_FIRST ? i : UI_FONT_LAST - UI_FONT_FIRST + 1];
}

int PictureText_Width(const char *text, int scale)
{
    int width = 0;

    for (; *text != '\0'; text++) {
        width += ((int)strcspn(Letter(*text), " ") + 1) * scale;
    }
    return width;
}

static void PutPixel(DisplayPicture *picture, int x, int y, const PictureColor *color)
{
    if (x >= 0 && x < picture->width && y >= 0 && y < picture->height) {
        memcpy(picture->pixels[y][x], color->part, 3);
    }
}

static void PutLetters(DisplayPicture *picture, int x, int y, int scale, const char *text, const PictureColor *color)
{
    for (; *text != '\0'; text++) {
        const char *p = Letter(*text);
        int width = (int)strcspn(p, " "), column = 0, row = 0, i;

        for (; *p != '\0'; p++) {
            if (*p == ' ') {
                column = 0;
                row++;
                continue;
            }
            for (i = 0; *p == '1' && i < scale * scale; i++) {
                PutPixel(picture, x + column * scale + i % scale, y + row * scale + i / scale, color);
            }
            column++;
        }
        x += (width + 1) * scale;
    }
}

void PictureText_Put(DisplayPicture *picture, int x, int y, int scale, const char *text, const PictureColor *color)
{
    PutLetters(picture, x + 1, y + 1, scale, text, &sShadow);
    PutLetters(picture, x, y, scale, text, color);
}

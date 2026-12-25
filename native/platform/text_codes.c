/* The change from decoded text to glyph codes (text_codes.h). */
#include "text_codes.h"

#include "data_load.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    unsigned short *codes;
    size_t count, used;
} Output;

static const char kTooMany[] = "The text gives more codes than the object has.";
static const char kBadItem[] = "An item in braces is not correct, or its closing brace is missing.";

static int Put(Output *out, unsigned int code, size_t times)
{
    if (times > out->count - out->used) {
        return 0;
    }
    while (times-- != 0) {
        out->codes[out->used++] = (unsigned short)code;
    }
    return 1;
}

/* One character of UTF-8. The result is its length, or 0 if it is not correct. */
static size_t Character(const unsigned char *s, size_t left, unsigned int *character)
{
    static const unsigned int smallest[5] = { 0, 0, 0x80, 0x800, 0x10000 };
    size_t length = s[0] < 0x80 ? 1 : s[0] < 0xC0 ? 0 : s[0] < 0xE0 ? 2 : s[0] < 0xF0 ? 3 : s[0] < 0xF8 ? 4 : 0;
    unsigned int value;
    size_t i;

    if (length == 0 || length > left) {
        return 0;
    }
    value = length == 1 ? s[0] : s[0] & (0x7Fu >> length);
    for (i = 1; i < length; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            return 0;
        }
        value = value << 6 | (s[i] & 0x3F);
    }
    *character = value;
    return value >= smallest[length] ? length : 0;
}

static const TextMapRow *Find(unsigned int character)
{
    size_t low = 0, high = gGame->text->map_count;

    while (low < high) {
        size_t middle = low + (high - low) / 2;

        if (gGame->text->map[middle].character < character) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low < gGame->text->map_count && gGame->text->map[low].character == character ? &gGame->text->map[low] : NULL;
}

static const TextNameRow *Name(const TextNameRow *rows, size_t count, const char *name, size_t length)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (strlen(rows[i].name) == length && memcmp(rows[i].name, name, length) == 0) {
            return &rows[i];
        }
    }
    return NULL;
}

/* A decimal number with no zero at its start, from 0 to LIMIT. If not: -1. */
static long Number(const char *s, size_t length, long limit)
{
    long value = 0;
    size_t i;

    if (length == 0 || (length > 1 && s[0] == '0')) {
        return -1;
    }
    for (i = 0; i < length; i++) {
        if (s[i] < '0' || s[i] > '9' || (value = value * 10 + (s[i] - '0')) > limit) {
            return -1;
        }
    }
    return value;
}

/* Four digits, 0-9 and A-F. If not: -1. */
static long Hex(const char *s, size_t length)
{
    long value = 0;
    size_t i;

    if (length != 4) {
        return -1;
    }
    for (i = 0; i < length; i++) {
        int digit = s[i] >= '0' && s[i] <= '9' ? s[i] - '0' : s[i] >= 'A' && s[i] <= 'F' ? s[i] - 'A' + 10 : -1;

        if (digit < 0) {
            return -1;
        }
        value = value << 4 | digit;
    }
    return value;
}

/* One item in braces. S is the text between the braces. */
static const char *Item(Output *out, const char *s, size_t length)
{
    const char *colon = memchr(s, ':', length);
    const TextNameRow *row;
    size_t times = 1;
    long value = Hex(s, length);

    if (value < 0 && s[0] == '0' && (length == 1 || s[1] == '*')) {
        value = 0;
        if (length > 1) {
            long run = Number(s + 2, length - 2, 0x200000);

            if (run <= 0) {
                return "The number of zero codes is not correct.";
            }
            times = (size_t)run;
        }
    } else if (value < 0 && colon != NULL) {
        size_t name = (size_t)(colon - s);

        row = Name(gGame->text->pauses, gGame->text->pause_count, s, name);
        value = Number(colon + 1, length - name - 1, 0xFFF);
        if (row == NULL || value < 0) {
            return "There is no control code with this name and count.";
        }
        value |= row->code;
    } else if (value < 0) {
        row = Name(gGame->text->names, gGame->text->name_count, s, length);
        if (row == NULL) {
            return "There is no control code with this name.";
        }
        value = row->code;
    }
    return Put(out, (unsigned int)value, times) ? NULL : kTooMany;
}

const char *Text_ToCodes(const char *text, size_t length, unsigned short *codes, size_t count, size_t *at)
{
    Output out = { codes, count, 0 };

    for (*at = 0; *at < length;) {
        const char *s = text + *at;

        if (*s == '{') {
            const char *end = memchr(s, '}', length - *at);
            const char *problem;

            if (end == NULL || end == s + 1) {
                return kBadItem;
            }
            problem = Item(&out, s + 1, (size_t)(end - s) - 1);
            if (problem != NULL) {
                return problem;
            }
            *at += (size_t)(end - s) + 1;
        } else {
            unsigned int character;
            size_t size = Character((const unsigned char *)s, length - *at, &character);
            const TextMapRow *row = size != 0 ? Find(character) : NULL;

            if (row == NULL) {
                return "The code map of this disc does not have this character.";
            }
            if (!Put(&out, row->code, 1)) {
                return kTooMany;
            }
            *at += size;
        }
    }
    return out.used == count ? NULL : "The text gives fewer codes than the object has.";
}

static size_t PutCharacter(char *text, unsigned int character)
{
    if (character < 0x80) {
        text[0] = (char)character;
        return 1;
    }
    if (character < 0x800) {
        text[0] = (char)(0xC0 | character >> 6);
        text[1] = (char)(0x80 | (character & 0x3F));
        return 2;
    }
    /* The maps have no character after U+FFFF. */
    text[0] = (char)(0xE0 | character >> 12);
    text[1] = (char)(0x80 | (character >> 6 & 0x3F));
    text[2] = (char)(0x80 | (character & 0x3F));
    return 3;
}

/* The text of one code that is not 0. */
static size_t PutCode(char *text, unsigned int code)
{
    const TextMap *map = gGame->text;
    size_t i;

    for (i = 0; i < map->map_count; i++) {
        if (map->map[i].code == code) {
            return PutCharacter(text, map->map[i].character);
        }
    }
    for (i = 0; i < map->name_count; i++) {
        if (map->names[i].code == code) {
            return (size_t)sprintf(text, "{%s}", map->names[i].name);
        }
    }
    for (i = 0; i < map->pause_count; i++) {
        if (map->pauses[i].code == (code & 0xF000)) {
            return (size_t)sprintf(text, "{%s:%u}", map->pauses[i].name, code & 0xFFF);
        }
    }
    return (size_t)sprintf(text, "{%04X}", code);
}

size_t Text_FromCodes(const unsigned short *codes, size_t count, char *text)
{
    size_t i, used = 0;

    for (i = 0; i < count; i++) {
        size_t zeros = 0;

        while (i + zeros < count && codes[i + zeros] == 0) {
            zeros++;
        }
        if (zeros > 1) {
            used += (size_t)sprintf(text + used, "{0*%lu}", (unsigned long)zeros);
            i += zeros - 1;
        } else if (zeros == 1) {
            used += (size_t)sprintf(text + used, "{0}");
        } else {
            used += PutCode(text + used, codes[i]);
        }
    }
    text[used] = 0;
    return used;
}

/*
 * The functions of LIBC2 (the C library of PsyQ) that the game calls, and
 * __main of LIBSN. All functions in this file are complete.
 *
 * They are not calls to the C library of the host, because the results are not
 * the same: the PsyQ functions accept a null pointer, strcmp gives a difference
 * of two signed characters, and atoi reads 0x, 0b and octal numbers. The
 * behavior here was read from the library code of the US exe. The JP code of rand
 * is the same.
 */
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "common.h"
#include "platform.h"

void Psx___main(void);
s32 Psx_atoi(const char *text);
s32 Psx_rand(void);
void *Psx_bcopy(const void *source, void *target, s32 count);
void *Psx_bzero(void *target, s32 count);
void *Psx_memcpy(void *target, const void *source, s32 count);
void *Psx_memset(void *target, s32 value, s32 count);
char *Psx_strcat(char *target, const char *source);
s32 Psx_strcmp(const char *a, const char *b);
char *Psx_strcpy(char *target, const char *source);
char *Psx_strncat(char *target, const char *source, s32 count);
s32 Psx_strncmp(const char *a, const char *b, s32 count);
char *Psx_strncpy(char *target, const char *source, s32 count);
s32 Psx_printf(const char *format, ...);
s32 Psx_sprintf(char *target, const char *format, ...);

/* __main calls the C++ constructors. The list of this program is empty: its
 * count is 0 in the US exe (0x8002BC78). So there is no work. */
void Psx___main(void)
{
}

static s32 Digit(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    }
    return INT_MAX;
}

s32 Psx_atoi(const char *text)
{
    u32 value = 0;
    u32 sign = 1;
    s32 base = 10;

    if (text == NULL) {
        return 0;
    }
    while (*text == ' ' || (*text >= '\t' && *text <= '\r')) {
        text++;
    }
    while (*text == '-') {
        sign = 0u - sign;
        text++;
    }
    if (*text == '0') {
        text++;
        if (*text == 'x' || *text == 'X') {
            base = 16;
            text++;
        } else if (*text == 'b' || *text == 'B') {
            base = 2;
            text++;
        } else {
            base = 8;
        }
    }
    while (Digit(*text) < base) {
        value = value * (u32)base + (u32)Digit(*text++);
    }
    return (s32)(value * sign);
}

/* The start code of the exe clears this word, and the game never calls srand. */
u32 gRandState;

s32 Psx_rand(void)
{
    gRandState = gRandState * 0x41C64E6Du + 0x3039u;
    return (s32)(gRandState >> 16 & 0x7FFF);
}

/* The PsyQ functions copy from the first byte to the last byte. If the two
 * areas overlap, this order is a part of the result. */
static void CopyForward(void *target, const void *source, s32 count)
{
    volatile u8 *out = target;
    const u8 *in = source;

    while (count > 0) {
        *out++ = *in++;
        count--;
    }
}

void *Psx_bcopy(const void *source, void *target, s32 count)
{
    if (source == NULL) {
        return NULL;
    }
    CopyForward(target, source, count);
    return (void *)source;
}

void *Psx_memcpy(void *target, const void *source, s32 count)
{
    if (target == NULL) {
        return NULL;
    }
    CopyForward(target, source, count);
    return target;
}

void *Psx_memset(void *target, s32 value, s32 count)
{
    if (target == NULL || count <= 0) {
        return NULL;
    }
    return memset(target, value, (size_t)count);
}

void *Psx_bzero(void *target, s32 count)
{
    return Psx_memset(target, 0, count);
}

char *Psx_strcpy(char *target, const char *source)
{
    char *out = target;

    if (target == NULL || source == NULL) {
        return NULL;
    }
    while ((*out++ = *source++) != '\0') {
    }
    return target;
}

char *Psx_strcat(char *target, const char *source)
{
    if (target == NULL || source == NULL) {
        return NULL;
    }
    /* Two strings with the same end: the library does nothing. */
    if (target + strlen(target) == source + strlen(source)) {
        return NULL;
    }
    Psx_strcpy(target + strlen(target), source);
    return target;
}

char *Psx_strncat(char *target, const char *source, s32 count)
{
    char *out;

    if (target == NULL || source == NULL) {
        return NULL;
    }
    out = target + strlen(target);
    while ((*out = *source++) != '\0') {
        if (--count < 0) {
            *out = '\0';
            break;
        }
        out++;
    }
    return target;
}

s32 Psx_strncmp(const char *a, const char *b, s32 count)
{
    if (a == NULL || b == NULL) {
        return a == b ? 0 : a == NULL ? -1 : 1;
    }
    for (; count > 0; count--, a++, b++) {
        if (*a != *b) {
            return (signed char)*a - (signed char)*b;
        }
        if (*a == '\0') {
            break;
        }
    }
    return 0;
}

s32 Psx_strcmp(const char *a, const char *b)
{
    if (a == NULL || b == NULL) {
        return a == b ? 0 : a == NULL ? -1 : 1;
    }
    while (*a == *b && *a != '\0') {
        a++;
        b++;
    }
    return (signed char)*a - (signed char)*b;
}

char *Psx_strncpy(char *target, const char *source, s32 count)
{
    s32 i;

    if (target == NULL || source == NULL) {
        return NULL;
    }
    for (i = 0; i < count; i++) {
        target[i] = *source;
        if (*source != '\0') {
            source++;
        }
    }
    return target;
}

/* Write a formatted text to FILE or to TARGET. A PS1 `long` has 32 bits, so the
 * sizes h, l and L need care: a format goes to the host one part at a time, and
 * each number is an int. The function stops at a part that it does not know. */
static s32 Format(FILE *file, char *target, const char *format, va_list args)
{
    s32 total = 0;

    while (*format != '\0') {
        char part[32];
        size_t length = 0;
        int width = 0, precision = -1, half = 0, written;
        const char *start = format;

        if (*format != '%') {
            if (file != NULL) {
                fputc(*format, file);
            } else {
                target[total] = *format;
            }
            total++;
            format++;
            continue;
        }
        part[length++] = *format++;
        while (*format != '\0' && strchr("-+ #0", *format) != NULL) {
            if (memchr(part + 1, *format, length - 1) == NULL) {
                part[length++] = *format;
            }
            format++;
        }
        if (*format == '*') {
            width = va_arg(args, int);
            format++;
        } else {
            while (*format >= '0' && *format <= '9') {
                width = width * 10 + (*format++ - '0');
            }
        }
        if (*format == '.') {
            format++;
            precision = 0;
            if (*format == '*') {
                precision = va_arg(args, int);
                format++;
            } else {
                while (*format >= '0' && *format <= '9') {
                    precision = precision * 10 + (*format++ - '0');
                }
            }
        }
        while (*format == 'h' || *format == 'l' || *format == 'L') {
            half |= *format++ == 'h';
        }
        part[length++] = '*';
        part[length++] = '.';
        part[length++] = '*';
        if (half && *format != '\0' && strchr("diouxX", *format) != NULL) {
            part[length++] = 'h';
        }
        part[length++] = *format;
        part[length] = '\0';

#define WRITE(value) \
    (file != NULL ? fprintf(file, part, width, precision, value) \
                  : sprintf(target + total, part, width, precision, value))
        switch (*format) {
        case 'd':
        case 'i':
            written = WRITE(va_arg(args, int));
            break;
        case 'u':
        case 'o':
        case 'x':
        case 'X':
            written = WRITE(va_arg(args, unsigned int));
            break;
        case 'c':
            written = WRITE(va_arg(args, int));
            break;
        case 's': {
            const char *text = va_arg(args, const char *);

            if (text == NULL) {
                Platform_Stop("The game printed a null string with the format \"%s\".", start);
            }
            written = WRITE(text);
            break;
        }
        case '%':
            if (length == 5 && width == 0) {
                written = 1;
                if (file != NULL) {
                    fputc('%', file);
                } else {
                    target[total] = '%';
                }
                break;
            }
            /* fall through */
        default:
            Platform_Stop("The game printed text with the format \"%s\". "
                          "The native build does not have this format.", start);
        }
#undef WRITE
        total += written;
        format++;
    }
    if (file == NULL) {
        target[total] = '\0';
    }
    return total;
}

/* The PS1 sends this text to the debug terminal. Here it goes to stdout. */
s32 Psx_printf(const char *format, ...)
{
    va_list args;
    s32 total;

    va_start(args, format);
    total = Format(stdout, NULL, format, args);
    va_end(args);
    return total;
}

s32 Psx_sprintf(char *target, const char *format, ...)
{
    va_list args;
    s32 total;

    va_start(args, format);
    total = Format(NULL, target, format, args);
    va_end(args);
    return total;
}

#ifndef TEXT_CODES_H
#define TEXT_CODES_H
/*
 * The change from decoded text to the glyph codes of the game. The syntax is in
 * docs/text-codec.md. tools/native/textcodec.py has the code maps, and
 * tools/native/nativedata.py writes them to text_map.c for this program, so
 * there is one record of the maps.
 */
#include <stddef.h>

typedef struct {
    unsigned int character; /* Unicode */
    unsigned short code;
} TextMapRow;

typedef struct {
    const char *name;
    unsigned short code;
} TextNameRow;

/* The code map of one disc (text_map.c). */
typedef struct {
    const TextMapRow *map; /* the characters, in ascending order */
    size_t map_count;
    const TextNameRow *names; /* {nl}: the code of a name */
    size_t name_count;
    const TextNameRow *pauses; /* {nl:N}: the code of a name for N = 0 */
    size_t pause_count;
} TextMap;

/*
 * With the code map of gGame (data_load.h), change TEXT (UTF-8, LENGTH bytes) to exactly COUNT codes, and write them to
 * CODES. The result is null. If the text is not correct, the result is a
 * sentence that tells the problem, and *AT is the byte of the text where it is.
 */
const char *Text_ToCodes(const char *text, size_t length, unsigned short *codes, size_t count, size_t *at);

#endif

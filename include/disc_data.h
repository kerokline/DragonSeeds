/*
 * Objects that take their values from the disc (docs/native-data.md).
 *
 * The disc's values are game data, so they are never in git. A tracked C file
 * holds only the definition of each object: its type, name, length and tag.
 *
 *     #define DISC_DATA "job/o1/data.h"
 *     #include "disc_data.h"
 *
 *     Rect16 gRects[11] DISC_INIT(gRects, SPRITE);
 *
 * The tag is the assumed purpose of the object. The list is in disc_tags.h.
 * Only gendata.py uses it: it is in the JSON file and in the loader table.
 *
 * PS1 build (PSX): DISC_INIT is an initializer. tools/native/gendata.py writes
 * its values from the disc to build/<version>/gen/, and the linked image must
 * have the retail SHA-1.
 *
 * Native build (DISC_DATA_LOADER): DISC_INIT is nothing, so the program holds
 * no game data. A loader fills each object before the game reads it. It gets
 * the objects from the table that `gendata.py table` writes, and it must stop
 * if one of them has no value.
 *
 * GENDATA_SCAN is for gendata.py only: it marks the definitions.
 *
 * This file has no include guard, because each data file sets DISC_DATA.
 */
#if defined(GENDATA_SCAN)
#define DISC_INIT(...) = GENDATA_VALUE(#__VA_ARGS__)
#elif defined(PSX)
#if !__has_include(DISC_DATA)
#error "The values of this file are not in build/<version>/gen/. They come from your disc. Run make (docs/native-data.md)."
#define DISC_INIT(name, tag)
#else
#include "ps1_addr.h"
#include DISC_DATA
#define DISC_INIT(name, tag) = name##_VALUE
#endif
#elif defined(DISC_DATA_LOADER)
#define DISC_INIT(name, tag)
#else
#error "These objects have no values. Define DISC_DATA_LOADER only in a program that fills them from the disc data (docs/native-data.md)."
#define DISC_INIT(name, tag)
#endif

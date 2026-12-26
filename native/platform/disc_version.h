#ifndef DISC_VERSION_H
#define DISC_VERSION_H
/*
 * The disc that the program plays: US or JP.
 *
 * One program has the game code of the two discs. Each disc has its own version of the
 * PsyQ library (US 4.3, JP 4.2), so some functions of the platform layer do their work
 * in two ways. They ask here, when the program runs. No file of the platform layer uses
 * VERSION_US or VERSION_JP: only the game C has these names (native/CMakeLists.txt).
 */

typedef struct {
    const char *name;            /* "us" or "jp" */
    const char *boot_file;       /* it tells which disc it is (docs/discs.md) */
    unsigned int overlay_address; /* where the game loads each overlay: gOverlayBase in src/main/data_load.c */
    unsigned int font_address;   /* the CLUT and the picture of the letters of LIBGPU, in the exe */
    int is_jp;
    int sectors;                 /* the whole dump: its size and its SHA-1 (docs/discs.md) */
    const char *sha1;
} DiscVersion;

#define DISC_VERSION_COUNT 2
extern const DiscVersion gDiscVersions[DISC_VERSION_COUNT];

/* The place of this disc in gDiscVersions, or -1 if there is no such disc. */
int Version_Find(const char *name);

/* Select the disc: "us" or "jp". Call it one time, before the game starts. The result is 0
   if there is no such disc. */
int Version_Select(const char *name);

/* The disc of this run. The program stops if none is selected. */
const DiscVersion *Version_Get(void);

/* 1 for the JP disc, and 0 for the US disc. */
int Version_IsJp(void);

#endif

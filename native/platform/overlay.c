/*
 * The load of an overlay (overlay.h).
 *
 * On the PS1, a read of JOB/NAME.X puts the code and the data of the overlay at one
 * address. All seven loaders of the game do this with CdRead. In the native program the
 * code is always there, and each object of an overlay has its own memory. So the read
 * goes to a buffer that the game does not use. When the read is complete, the objects
 * of that overlay get their first values again, as on the PS1.
 *
 * The values come from the data files (data_load.h), not from the buffer. The SHA-1 of
 * the buffer shows that the data files come from the same overlay. If not, the program
 * stops: with a changed disc it would use other data than the disc has. The cache has no
 * code, so there the read gives zeros, and the preparation did this check (disc_files.h).
 */
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "cd_reads.h"
#include "data_load.h"
#include "disc_image.h"
#include "disc_version.h"
#include "overlay.h"
#include "platform.h"
#include "sha1.h"

/* The largest overlay is JOB/SM.X of the US disc: 461,016 bytes. */
#define OVERLAY_ROOM 0x80000

static unsigned char sMemory[OVERLAY_ROOM] __attribute__((aligned(16)));

/* The overlay that the current read loads. Null: the read is not for an overlay. */
static const char *sImage;
static unsigned int sSize;

static const char *sCurrent;
static void (*sListener)(const char *image);

static void SetCurrent(const char *image)
{
    sCurrent = image;
    if (sListener != NULL) {
        sListener(image);
    }
}

/* "dm" becomes "\\JOB\\DM.X;1". */
int Overlay_FindFile(const char *image, DiscFile *file)
{
    char path[32];
    size_t i;

    snprintf(path, sizeof(path), "\\JOB\\%s.X;1", image);
    for (i = 0; path[i] != '\0'; i++) {
        path[i] = (char)toupper((unsigned char)path[i]);
    }
    return Disc_FindFile(path, file);
}

static void ReadStarts(const CdRead *read)
{
    DiscFile file;
    size_t i;

    sImage = NULL;
    if (read->buffer != sMemory) {
        return;
    }
    for (i = 0; i < gGame->image_count; i++) {
        if (Overlay_FindFile(gGame->images[i], &file) && file.sector == read->sector) {
            break;
        }
    }
    if (i == gGame->image_count) {
        Platform_Stop("The game loaded sector %d of the disc as an overlay. No overlay starts there.",
                      read->sector);
    }
    if (read->count != (int)((file.size + DISC_SECTOR_SIZE - 1) / DISC_SECTOR_SIZE) || file.size > OVERLAY_ROOM) {
        Platform_Stop("The game loaded %d sectors of the overlay %s. The file has %u bytes.", read->count,
                      gGame->images[i], file.size);
    }
    sImage = gGame->images[i];
    SetCurrent(NULL);
    sSize = file.size;
}

static void ReadEnds(const CdRead *read)
{
    const char *image = sImage;
    char is[41];
    Sha1 sha;
    size_t i;

    (void)read;
    if (image == NULL) {
        return;
    }
    sImage = NULL;
    Sha1Start(&sha);
    Sha1Add(&sha, sMemory, sSize);
    Sha1End(&sha, is);
    for (i = 0; i < gGame->table_count && !Disc_IsCache(); i++) {
        if (strcmp(gGame->tables[i]->image, image) == 0 && strcmp(gGame->tables[i]->image_sha1, is) != 0) {
            Platform_Stop("The overlay %s of this disc is not the one that this program knows. "
                          "Its SHA-1 is %s. It must be %s.", image, is, gGame->tables[i]->image_sha1);
        }
    }
    Data_FillImage(image);
    SetCurrent(image);
}

const char *Overlay_Current(void)
{
    return sCurrent;
}

void Overlay_SetListener(void (*listener)(const char *image))
{
    sListener = listener;
}

void Overlay_Start(void)
{
    Ps1_SetPlace(Version_Get()->overlay_address, sMemory);
    Cd_SetReadListeners(ReadStarts, ReadEnds);
}

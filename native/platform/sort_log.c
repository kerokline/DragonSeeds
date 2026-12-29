/*
 * The log of the 2D parts (sort_log.h).
 */
#include <stdio.h>

#include "gs_state.h"
#include "overlay.h"
#include "platform.h"
#include "smooth_battle.h"
#include "sort_log.h"

/* An object this near to a local variable is on the stack. No object of the game is. */
#define STACK_BYTES 0x80000

static FILE *sFile;
static const void *sScene;
static unsigned int sPass;
static int sIsSmooth; /* the picture of this pass has a record */

static void PartDrawn(const GsSortedPart *part)
{
    char here;
    size_t object = (size_t)part->object, stack = (size_t)&here;

    fprintf(sFile, "%c ", part->kind);
    if ((object > stack ? object - stack : stack - object) < STACK_BYTES) {
        fputs("stack", sFile);
    } else {
        fprintf(sFile, "%llx", (unsigned long long)object);
    }
    fprintf(sFile, " %llx %d %d %d %d %x %x %d\n", (unsigned long long)(size_t)part->caller, part->x, part->y, part->w,
            part->h, part->texture, part->color, (int)Smooth_NextMark());
    sIsSmooth |= Smooth_HasRecord();
}

void SortLog_Start(const char *path)
{
    sFile = fopen(path, "wb");
    if (sFile == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
    fprintf(sFile, "base %llx\n", (unsigned long long)(size_t)SortLog_Start);
    Gs_SetSortListener(PartDrawn);
}

void SortLog_Scene(const void *caller)
{
    sScene = caller;
}

void SortLog_NextPass(void)
{
    const char *overlay = Overlay_Current();

    if (sFile == NULL) {
        return;
    }
    fprintf(sFile, "P %u %s %llx %d\n", ++sPass, overlay != NULL ? overlay : "-",
            (unsigned long long)(size_t)sScene, sIsSmooth);
    sScene = NULL;
    sIsSmooth = 0;
}

void SortLog_Close(void)
{
    if (sFile != NULL && fclose(sFile) != 0) {
        Platform_Stop("The program cannot write the log of the parts.");
    }
    sFile = NULL;
}

/*
 * The log of the sound functions (sound_log.h).
 */
#include <stdarg.h>
#include <stdio.h>

#include "frame_clock.h"
#include "sound_log.h"

static FILE *sLog; /* null: no log */

void Sound_SetLog(FILE *file)
{
    sLog = file;
}

/* The number is the frame of the frame clock, so two runs with the same input give the
   same log. */
void Sound_Log(const char *format, ...)
{
    va_list args;

    if (sLog == NULL) {
        return;
    }
    fprintf(sLog, "sound: frame %u: ", Clock_StepCount());
    va_start(args, format);
    vfprintf(sLog, format, args);
    va_end(args);
    fputc('\n', sLog);
}

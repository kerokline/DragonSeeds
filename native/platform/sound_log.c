/*
 * The log of the sound functions (sound_log.h).
 */
#include <stdarg.h>
#include <stdio.h>

#include "frame_clock.h"
#include "sound_log.h"

static FILE *sLog; /* null: no log */
static void (*sFunction)(const char *text);

void Sound_SetLog(FILE *file)
{
    sLog = file;
}

void Sound_SetLogFunction(void (*function)(const char *text))
{
    sFunction = function;
}

/* The number is the frame of the frame clock, so two runs with the same input give the
   same log. */
void Sound_Log(const char *format, ...)
{
    char text[256];
    va_list args;

    if (sLog == NULL && sFunction == NULL) {
        return;
    }
    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (sLog != NULL) {
        fprintf(sLog, "sound: frame %u: %s\n", Clock_StepCount(), text);
    }
    if (sFunction != NULL) {
        sFunction(text);
    }
}

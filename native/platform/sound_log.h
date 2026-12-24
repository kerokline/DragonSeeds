#ifndef SOUND_LOG_H
#define SOUND_LOG_H
/*
 * The log of the sound functions. Each call of a function of LIBSND is one line.
 */
#include <stdio.h>

#include "platform.h"

/* Set the file for the log. Null: there is no log, as at the start. */
void Sound_SetLog(FILE *file);

/* Write one line. The arguments are those of printf. */
void Sound_Log(const char *format, ...) PLATFORM_FORMAT(1, 2);

#endif

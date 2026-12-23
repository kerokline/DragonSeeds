#ifndef SOUND_LOG_H
#define SOUND_LOG_H
/*
 * The log of the sound functions (sound_no_device.c). Each call of a function of
 * LIBSND is one line, and a function that does nothing has "no effect" there.
 */
#include <stdio.h>

/* Set the file for the log. Null: the log goes to stderr, as at the start. */
void Sound_SetLog(FILE *file);

#endif

/*
 * The stop functions of the platform layer.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "platform.h"

#define MOST_MESSAGE 1024

static void (*sStopFunction)(const char *message);

void Platform_SetStopFunction(void (*function)(const char *message))
{
    sStopFunction = function;
}

void Platform_Stop(const char *format, ...)
{
    void (*function)(const char *message) = sStopFunction;
    char message[MOST_MESSAGE];
    va_list args;

    va_start(args, format);
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    fflush(stdout);
    fprintf(stderr, "Dragon Seeds stopped. %s\n", message);
    if (function != NULL) {
        /* One time only: the function can stop the program too. */
        sStopFunction = NULL;
        function(message);
    }
    exit(PLATFORM_EXIT_NOT_READY);
}

void Platform_StopAtFunction(const char *name)
{
    Platform_Stop("The game called the library function %s. "
                  "The native build does not have this function yet.", name);
}

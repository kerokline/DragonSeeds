/*
 * The stop functions of the platform layer, and the check of the host.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "platform.h"

#define MOST_MESSAGE 1024

static void (*sStopFunction)(const char *message);
static int (*sAskFunction)(const char *message);

void Platform_SetStopFunction(void (*function)(const char *message))
{
    sStopFunction = function;
}

void Platform_SetAskFunction(int (*function)(const char *message))
{
    sAskFunction = function;
}

int Platform_AskAgain(const char *format, ...)
{
    char message[MOST_MESSAGE];
    va_list args;

    if (sAskFunction == NULL) {
        return 0;
    }
    va_start(args, format);
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    fprintf(stderr, "%s\n", message);
    return sAskFunction(message);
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

void Platform_CheckHost(void)
{
#ifdef _WIN32
    if (GetACP() != CP_UTF8) {
        Platform_Stop("This program needs Windows 10 version 1903, or a later version.");
    }
#endif
}

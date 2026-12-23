/*
 * The two stop functions of the platform layer.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "platform.h"

void Platform_Stop(const char *format, ...)
{
    va_list args;

    fflush(stdout);
    fputs("Dragon Seeds stopped. ", stderr);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputc('\n', stderr);
    exit(PLATFORM_EXIT_NOT_READY);
}

void Platform_StopAtFunction(const char *name)
{
    Platform_Stop("The game called the library function %s. "
                  "The native build does not have this function yet.", name);
}

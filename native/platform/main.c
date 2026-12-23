/*
 * The start of the native program, and its two stop functions.
 *
 * The build gives GAME_ENTRY: the name of the main function of the game, with
 * the prefix of its disc.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "platform.h"

void GAME_ENTRY(void);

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

int main(void)
{
    GAME_ENTRY();
    Platform_Stop("The main function of the game returned. This is an error.");
}

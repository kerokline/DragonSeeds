/*
 * The start of the native program, and its two stop functions.
 *
 * The build gives GAME_ENTRY: the name of the main function of the game, with
 * the prefix of its disc.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "platform.h"

#define EXIT_WRONG_OPTIONS 2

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

static void PrintHelp(FILE *out)
{
    fprintf(out,
            "dragon-seeds-%s --data FOLDER\n"
            "    Start the game with the data files in FOLDER.\n"
            "dragon-seeds-%s --check-data FOLDER --out OUTPUT\n"
            "    Load the data files in FOLDER, and write the objects of the program to\n"
            "    OUTPUT. nativedata.py check uses this option. The game does not start.\n"
            "dragon-seeds-%s --help\n"
            "    Show this text.\n"
            "\n"
            "The data files come from your disc. The program does not include them.\n"
            "To make them, run these commands in the folder of the repo:\n"
            "    make extract VERSION=%s\n"
            "    python3 tools/native/nativedata.py json --version %s\n"
            "The second command writes them to build/%s/native/data.\n",
            gDataDisc, gDataDisc, gDataDisc, gDataDisc, gDataDisc, gDataDisc);
}

int main(int argc, char **argv)
{
    const char *data = NULL, *check = NULL, *out = NULL;
    int i;

    for (i = 1; i < argc; i++) {
        const char **value = strcmp(argv[i], "--data") == 0         ? &data
                             : strcmp(argv[i], "--check-data") == 0 ? &check
                             : strcmp(argv[i], "--out") == 0        ? &out
                                                                    : NULL;

        if (strcmp(argv[i], "--help") == 0) {
            PrintHelp(stdout);
            return 0;
        }
        if (value == NULL || i + 1 == argc || *value != NULL) {
            fprintf(stderr, "The option %s is not correct.\n\n", argv[i]);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        *value = argv[++i];
    }
    if ((check != NULL) != (out != NULL) || (check != NULL && data != NULL)) {
        fputs("Use --check-data and --out together, and without --data.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (check != NULL) {
        Data_Check(check, out);
        return 0;
    }
    if (data == NULL) {
        fputs("The program has no game data. Give the folder of the data files with --data.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    Data_SetFolder(data);
    Data_FillImage("exe");
    GAME_ENTRY();
    Platform_Stop("The main function of the game returned. This is an error.");
}

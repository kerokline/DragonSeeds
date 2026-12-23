#ifndef PLATFORM_H
#define PLATFORM_H
/*
 * The platform layer of the native build (docs/PLAN.md, section 4). It is our
 * own code. It takes the place of the PsyQ library and of the PS1 hardware.
 *
 * A function here is complete, or it stops the program with a message
 * (CLAUDE.md, rule 4). It never gives an empty result in place of the work.
 */

/* The exit code of a program that stops at a part that is not ready. */
#define PLATFORM_EXIT_NOT_READY 3

#if defined(__GNUC__)
#define PLATFORM_NORETURN __attribute__((noreturn))
#else
#define PLATFORM_NORETURN
#endif

/* Print the name of a library function that is not ready, and stop. */
void Platform_StopAtFunction(const char *name) PLATFORM_NORETURN;

/* Print a message, and stop. The arguments are those of printf. */
void Platform_Stop(const char *format, ...) PLATFORM_NORETURN;

#endif
